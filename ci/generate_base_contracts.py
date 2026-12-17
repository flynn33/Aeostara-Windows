#!/usr/bin/env python3
# Copyright (c) 2026 James Daley, Raven Forge Software.
# SPDX-License-Identifier: Apache-2.0
"""Reproduce the SDK's native structural tables and isolated test samples.

Run from a development checkout. Supply a local base repository containing PIN.
The fixed Git tree is read directly, without using the working tree or a network.
No base files or tooling are needed by the SDK build or runtime.
"""
from __future__ import annotations

import argparse
import io
import json
from pathlib import Path
import subprocess
import tarfile

ROOT = Path(__file__).resolve().parents[1]
PIN = "22cf8e5d15f8738ac39abfed1b0337fd135dd12a"
TYPES = {"null": 1, "boolean": 2, "number": 4, "integer": 8,
         "string": 16, "array": 32, "object": 64}
PATTERNS = {
    r"^($|/.*)": "Pointer",
    r"^ASH-[A-Z]+-[A-Z]+-[0-9]{3}$": "Rule",
    r"^APS-ORBIT-(0[0-9]|[12][0-9]|3[01])$": "Orbit",
    r"^APS-CW-(0[0-9]|1[0-5])$": "Codeword",
    r"^APS-TRANSITION-CW-(0[0-9]|1[0-5])$": "Transition",
    r"^APS-REALM-([0-4][0-9]{2}|50[0-9]|51[01])$": "Realm",
    r"^[0-9a-f]{64}$": "Digest",
    r"^[01]{9}$": "Signature",
    r"\S": "Nonblank",
}


def load_base(base: Path):
    archive = subprocess.check_output([
        "git", "-C", str(base), "archive", "--format=tar", PIN,
        "specs/contracts", "fixtures/schema_examples",
    ])
    schemas, examples = {}, {}
    with tarfile.open(fileobj=io.BytesIO(archive), mode="r:") as stream:
        for entry in stream:
            name = Path(entry.name).name
            if name.endswith(".schema.json"):
                schemas[name.removesuffix(".schema.json")] = json.load(stream.extractfile(entry))
            elif name.endswith(".example.json"):
                examples[name.removesuffix(".example.json")] = json.load(stream.extractfile(entry))
    if schemas.keys() != examples.keys() or len(schemas) != 61:
        raise ValueError("Unexpected inventory of schemas and examples")
    return schemas, examples


def compact(value) -> str:
    return json.dumps(value, separators=(",", ":"))


def raw_string(value) -> str:
    body = compact(value)
    if ')AE"' in body or len(body) > 16000:
        raise ValueError("Invalid C++ raw literal")
    return 'R"AE(' + body + ')AE"'


def literal(value) -> str:
    if isinstance(value, (list, dict)):
        return "Json::parse(" + raw_string(value) + ")"
    return "Json(" + ("nullptr" if value is None else compact(value)) + ")"


def brace(items) -> str:
    return "{" + ", ".join(items) + "}"


def tables(schemas: dict, names: list[str]) -> str:
    nodes = {}
    active_refs = set()

    def compile_node(schema: dict) -> int:
        def subnodes(branches):
            return brace(str(compile_node(branch)) for branch in branches)

        if "$ref" in schema:
            name = schema["$ref"].removesuffix(".schema.json")
            if name in active_refs or len(schema) != 1:
                raise ValueError("Unsupported reference " + name)
            active_refs.add(name)
            node = compile_node(schemas[name])
            active_refs.remove(name)
            return node

        source = dict(schema)
        for key in ("title", "description", "$schema"):
            source.pop(key, None)
        # Emit designated initializers in Descriptor field order.
        fields = {}
        if "type" in source:
            types = source.pop("type")
            fields["typeMask"] = sum(TYPES[t] for t in ([types] if isinstance(types, str) else types))
        if "required" in source:
            fields["required"] = brace(map(compact, source.pop("required")))
        if "properties" in source:
            fields["fields"] = brace(brace((compact(k), str(compile_node(v))))
                                     for k, v in source.pop("properties").items())
        if source.pop("additionalProperties", True) is False:
            fields["closed"] = "true"
        if "items" in source:
            items = source.pop("items")
            if isinstance(items, list):
                fields["positions"] = subnodes(items)
            else:
                fields["item"] = compile_node(items)
        for key in ("minItems", "maxItems", "uniqueItems", "minimum", "maximum"):
            if key in source:
                fields[key] = compact(source.pop(key))
        if "minLength" in source:
            if source.pop("minLength") != 1:
                raise ValueError("Only nonempty string constraints are supported")
            fields["nonempty"] = "true"
        if "pattern" in source:
            fields["pattern"] = "Pattern::" + PATTERNS[source.pop("pattern")]
        if "const" in source:
            fields["exact"] = literal(source.pop("const"))
        if "enum" in source:
            fields["choices"] = brace(map(literal, source.pop("enum")))
        for key in ("allOf", "anyOf", "oneOf"):
            if key in source:
                fields[key] = subnodes(source.pop(key))
        for key, field in (("not", "excluded"), ("if", "condition"),
                           ("then", "whenTrue"), ("else", "whenFalse")):
            if key in source:
                fields[field] = compile_node(source.pop(key))
        if source:
            raise ValueError(f"Unsupported schema keywords {source}")
        descriptor = brace(f".{field} = {value}" for field, value in fields.items())
        return nodes.setdefault(descriptor, len(nodes))

    roots = [compile_node(schemas[name]) for name in names]
    return "\n".join([
        f"// Structural descriptors derived from flynn33/aeostara {PIN}.",
        "const Descriptor& descriptorAt(std::size_t index) {",
        "    static const Descriptor values[]{",
        *(f"        /* {index} */ {fields}," for fields, index in nodes.items()),
        "    };",
        "    return values[index];",
        "}",
        "constexpr std::array<std::size_t, contractCount> roots" + brace(map(str, roots)) + ";",
        "constexpr std::array<std::string_view, contractCount> names" + brace(map(compact, names)) + ";",
    ])


def tests(schemas: dict, examples: dict, names: list[str]) -> str:
    lines = [
        f"    // Test-only cases derived from flynn33/aeostara {PIN}.",
        "    static Json example(ContractKind kind) {",
        "        switch (kind) {",
        *(f"        case ContractKind::{name}: return Json::parse({raw_string(examples[name])});"
          for name in names),
        '        default: throw std::invalid_argument("Unknown example");',
        "        }",
        "    }",
        "public:",
    ]
    for name in names:
        schema = schemas[name]
        lines += [
            f"    TEST_METHOD({name}_StructuralBoundary) {{",
            f"        constexpr auto kind = ContractKind::{name};",
            "        const Json sample = example(kind);",
            f'        Assert::IsTrue(contract_name(kind) == "{name}");',
            "        check(kind, sample, true);",
            "        check(kind, false, false);",
        ]
        if "enum" in schema:
            lines.append('        check(kind, "UNRECOGNIZED_ENUM", false);')
        if "required" in schema:
            lines.append("        requiredFields(kind, sample, " + brace(map(compact, schema["required"])) + ");")
        if schema.get("additionalProperties") is False:
            lines.append('        invalidField(kind, sample, "unrecognizedField", 0);')
        for key, field in schema.get("properties", {}).items():
            if not field:
                continue  # Unconstrained JSON value.
            if "$ref" in field:
                field = schemas[field["$ref"].removesuffix(".schema.json")]
            prefix = f'        invalidField(kind, sample, "{key}", '
            lines.append(prefix + ("0" if field.get("type") == "boolean" else "false") + ");")
            if field.get("type") == "array":
                if field.get("minItems", 0) > 0:
                    lines.append(prefix + "Json::array());")
                if field.get("maxItems") is not None:
                    lines.append(f'        tooManyItems(kind, sample, "{key}");')
                lines.append(f'        invalidItem(kind, sample, "{key}");')
            if "enum" in field:
                lines.append(prefix + '"UNRECOGNIZED_ENUM");')
            if "pattern" in field:
                invalid = " " if field["pattern"] == r"\S" else "invalid pattern"
                lines.append(prefix + compact(invalid) + ");")
            if "const" in field:
                lines.append(prefix + ('false' if field["const"] is True else '"invalid constant"') + ");")
        lines.append("    }")
    return "\n".join(lines)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("base", type=Path)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    schemas, examples = load_base(args.base)
    # Append new contracts, keeping RC1 ContractKind ordinals stable.
    added = ["OperationalContext", "StateAssessment"]
    names = sorted(schemas.keys() - set(added)) + added
    changes = {
        "include/AeostaraCore/BaseContracts.h": {
            "kinds": "\n".join(f"    {name}," for name in names),
            "aliases": "\n".join(f"using {name} = ContractValue<ContractKind::{name}>;" for name in names),
        },
        "src/AeostaraCore/BaseContracts.cpp": {"tables": tables(schemas, names)},
        "tests/AeostaraCoreTests/BaseContractsTests.cpp": {"tests": tests(schemas, examples, names)},
    }
    stale = False
    for rel, sections in changes.items():
        path = ROOT / rel
        previous = current = path.read_text(encoding="utf-8")
        for label, body in sections.items():
            start = f"// BEGIN generated {label}\n"
            stop = f"// END generated {label}"
            before, tail = current.split(start)
            _, after = tail.split(stop)
            current = before + start + body + "\n" + stop + after
        if current != previous:
            if args.check:
                print(f"Stale contract output: {path}")
                stale = True
            else:
                path.write_text(current, encoding="utf-8")
    if not stale:
        print(f"Verified {len(names)} contracts and examples at {PIN}")
    return int(stale)


if __name__ == "__main__":
    raise SystemExit(main())
