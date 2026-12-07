import { execFile } from 'node:child_process';
import { mkdtemp, readFile, rm, stat, writeFile } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import { join } from 'node:path';

type Comparison = 'ordered' | 'unordered' | 'nested-unordered' | 'multiple-valid';

export interface LocalExample {
    input: string;
    expected?: string;
    comparison?: Comparison;
}

export interface LocalResult extends LocalExample {
    actual?: string;
    status: 'passed' | 'failed' | 'unchecked' | 'error';
    detail?: string;
    stdout?: string;
}

interface RunOptions {
    source: string;
    metadata: string;
    examples: readonly LocalExample[];
    compiler: string;
    headerPath: string;
    includeDirectory?: string;
    signal?: AbortSignal;
}

const scalarTypes = {
    integer: 'int',
    int: 'int',
    long: 'long long',
    longlong: 'long long',
    'long long': 'long long',
    float: 'double',
    double: 'double',
    bool: 'bool',
    boolean: 'bool',
    character: 'char',
    char: 'char',
    string: 'std::string',
    listnode: 'ListNode*',
    treenode: 'TreeNode*',
} as const;

type ScalarType = typeof scalarTypes[keyof typeof scalarTypes];
type CppType = ScalarType | { element: CppType };
type JsonValue = string | boolean | null | { number: string } | JsonValue[];

interface Signature {
    name: string;
    params: CppType[];
    result: CppType;
    outputParam?: number;
    prefixLengthFromReturn?: boolean;
}

function cppType(type: unknown): CppType | undefined {
    if (typeof type !== 'string' || type.length > 128) {
        return undefined;
    }
    const normalized = type.toLowerCase().trim();
    const nested = normalized.endsWith('[]')
        ? normalized.slice(0, -2)
        : /^list<(.+)>$/.exec(normalized)?.[1];
    if (nested) {
        const element = cppType(nested);
        return element ? { element } : undefined;
    }
    return Object.hasOwn(scalarTypes, normalized)
        ? scalarTypes[normalized as keyof typeof scalarTypes]
        : undefined;
}

function metadataRecord(raw: string): Record<string, unknown> | undefined {
    try {
        const value: unknown = JSON.parse(raw);
        return record(value);
    } catch {
        return undefined;
    }
}

function record(value: unknown): Record<string, unknown> | undefined {
    return value && typeof value === 'object' && !Array.isArray(value)
        ? value as Record<string, unknown>
        : undefined;
}

function signature(raw: string): Signature | undefined {
    const meta = metadataRecord(raw);
    if (!meta || meta.manual || meta.systemdesign || meta.systemDesign ||
        typeof meta.name !== 'string' || !/^[A-Za-z_][A-Za-z_0-9]*$/.test(meta.name) ||
        !Array.isArray(meta.params)) {
        return undefined;
    }
    const params = meta.params.map(param => cppType(record(param)?.type));
    if (params.some(param => !param)) {
        return undefined;
    }
    const typedParams = params as CppType[];
    const returnType = record(meta.return)?.type;
    const output = record(meta.output);
    if (output) {
        const index = output.paramindex;
        if (typeof index !== 'number' || !Number.isSafeInteger(index) || !typedParams[index]) {
            return undefined;
        }
        const result = typedParams[index];
        const prefixLengthFromReturn = output.size === 'ret';
        if (prefixLengthFromReturn ? typeof result !== 'object' || cppType(returnType) !== 'int'
            : output.size !== undefined || returnType !== 'void') {
            return undefined;
        }
        return { name: meta.name, params: typedParams, result, outputParam: index, prefixLengthFromReturn };
    }
    const result = cppType(returnType);
    return result ? { name: meta.name, params: typedParams, result } : undefined;
}

export function canRunLocally(metadata: string): boolean {
    return signature(metadata) !== undefined;
}

// Keep numeric tokens as text until converted to the declared C++ type. Using
// JavaScript numbers here would silently round some 64-bit LeetCode inputs.
function parseValues(source: string): { value: JsonValue; end: number }[] {
    const token = /\s*("(?:[^"\\\x00-\x1f]|\\(?:["\\/bfnrt]|u[0-9a-fA-F]{4}))*"|-?(?:0|[1-9]\d*)(?:\.\d+)?(?:[eE][+-]?\d+)?|true|false|null|[\[\],])/y;
    let cursor = 0;

    function take(): string {
        token.lastIndex = cursor;
        const match = token.exec(source);
        if (!match) {
            throw new Error('Expected a JSON value at character ' + (cursor + 1));
        }
        cursor = token.lastIndex;
        return match[1];
    }

    function parse(current: string, depth: number): JsonValue {
        if (depth > 64) {
            throw new Error('The example input is nested too deeply');
        }
        switch (current) {
            case 'null': return null;
            case 'true': return true;
            case 'false': return false;
            case '[': {
                const values: JsonValue[] = [];
                let item = take();
                if (item === ']') {
                    return values;
                }
                while (true) {
                    values.push(parse(item, depth + 1));
                    const separator = take();
                    if (separator === ']') {
                        return values;
                    }
                    if (separator !== ',') {
                        throw new Error('Expected a comma between array elements');
                    }
                    item = take();
                }
            }
            case ',': case ']': throw new Error('Expected a JSON value');
            default: return current.startsWith('"') ? JSON.parse(current) as string : { number: current };
        }
    }

    const values: { value: JsonValue; end: number }[] = [];
    while (cursor < source.length) {
        if (!/\S/.test(source.slice(cursor))) {
            break;
        }
        if (values.length && !/\s/.test(source[cursor])) {
            throw new Error('Separate the parameters with line breaks');
        }
        const value = parse(take(), 0);
        values.push({ value, end: cursor });
    }
    return values;
}

const namedEntities: Record<string, string> = {
    amp: '&', lt: '<', gt: '>', quot: '"', apos: "'", nbsp: ' ', minus: '-',
    ldquo: '"', rdquo: '"',
};

function statementText(html: string): string {
    return html
        .replace(/<br\b[^>]*>|<\/(?:p|pre|div|li|h[1-6]|tr)>/gi, '\n')
        .replace(/<[^>]*>/g, '')
        .replace(/&(#x[0-9a-f]+|#\d+|[a-z]+);/gi, (entity: string, value: string) => {
            if (!value.startsWith('#')) {
                return Object.hasOwn(namedEntities, value) ? namedEntities[value] : entity;
            }
            const code = value[1].toLowerCase() === 'x'
                ? Number.parseInt(value.slice(2), 16)
                : Number(value.slice(1));
            return code > 0 && code <= 0x10ffff ? String.fromCodePoint(code) : entity;
        })
        .replace(/\u00a0/g, ' ');
}

function outputComparison(statement: string): Comparison {
    if (/\border of the output and the order of the triplets does not matter\b/i.test(statement) ||
        /\bgroup the anagrams\b[\s\S]{0,150}\breturn the answer in any order\b/i.test(statement)) {
        return 'nested-unordered';
    }
    if (/\bany valid (?:answer|output|solution)\b|\bif there are multiple (?:valid )?(?:answers|solutions)\b|\breturn any (?:of them|one|answer|solution)\b/i.test(statement)) {
        return 'multiple-valid';
    }
    return /\breturn (?:the )?(?:answer|result|array|indices|list|elements) in any order\b|\border of the elements may be changed\b/i.test(statement)
        ? 'unordered'
        : 'ordered';
}

function expectedOutput(section: string, prefix: boolean): string | undefined {
    const output = /\bOutput\s*:\s*([\s\S]*?)(?=\bExplanation\s*:|$)/i.exec(section)?.[1]?.trim();
    if (!output) {
        return undefined;
    }
    // Some in-place problems show both the return value and the mutated
    // array. Its displayed prefix is the part the judge evaluates.
    if (!prefix) {
        return output;
    }
    const array = /\b[A-Za-z_]\w*\s*=\s*(\[[\s\S]*\])/.exec(output)?.[1] ?? output;
    return array
        .replace(/,\s*_(?:\s*,\s*_)*\s*\]$/, ']')
        .replace(/^\[\s*_(?:\s*,\s*_)*\s*\]$/, '[]');
}

export function extractExamples(
    content: string,
    exampleTestcases: string | readonly string[],
    rawMetadata: string,
): LocalExample[] {
    const statement = statementText(content);
    const comparison = outputComparison(statement);
    const sections = statement.split(/\bExample(?:\s+\d+)?\s*:/i)
        .slice(1)
        .map(section => section.split(/\b(?:Constraints|Follow[- ]up)\s*:/i)[0]);
    const params = metadataRecord(rawMetadata)?.params;
    const parsed = signature(rawMetadata);
    let inputs: readonly string[];
    if (typeof exampleTestcases !== 'string') {
        inputs = exampleTestcases;
    } else if (!exampleTestcases.trim()) {
        inputs = [];
    } else if (Array.isArray(params) && params.length) {
        const arity = params.length;
        try {
            const values = parseValues(exampleTestcases);
            if (values.length % arity !== 0) {
                return [];
            }
            const cases = [];
            for (let i = 0; i < values.length; i += arity) {
                const start = i === 0 ? 0 : values[i - 1].end;
                cases.push(exampleTestcases.slice(start, values[i + arity - 1].end).trim());
            }
            inputs = cases;
        } catch {
            return [];
        }
    } else {
        inputs = [];
    }
    return inputs.map((input, index) => {
        const displayed = sections.length === inputs.length ? sections[index] : '';
        return {
            input: input.trim(),
            expected: expectedOutput(displayed, parsed?.prefixLengthFromReturn === true),
            comparison,
        };
    });
}

function cppTypeName(type: CppType): string {
    return typeof type === 'string' ? type : 'std::vector<' + cppTypeName(type.element) + '>';
}

function cppString(value: string): string {
    // Three-digit octal escapes avoid C++ source encoding and prevent a
    // quoted or non-ASCII example string from changing driver syntax.
    const bytes = Buffer.from(value, 'utf8');
    const literal = Array.from(bytes, byte => '\\' + byte.toString(8).padStart(3, '0')).join('');
    return 'std::string("' + literal + '", ' + bytes.length + ')';
}

function cppNumber(token: string, type: 'int' | 'long long' | 'double'): string {
    if (type === 'double') {
        const value = Number(token);
        if (!Number.isFinite(value)) {
            throw new Error('Floating point input is out of range');
        }
        const literal = Object.is(value, -0) ? '-0' : String(value);
        return /[.e]/.test(literal) ? literal : literal + '.0';
    }
    if (!/^-?\d+$/.test(token)) {
        throw new Error('Expected an integer input');
    }
    const value = BigInt(token);
    const limit = type === 'int' ? 2n ** 31n : 2n ** 63n;
    if (value < -limit || value >= limit) {
        throw new Error('Integer input is out of range for ' + type);
    }
    if (type === 'int') {
        return value.toString();
    }
    return value === -limit ? '(-9223372036854775807LL - 1LL)' : value.toString() + 'LL';
}

function cppLiteral(value: JsonValue, type: CppType): string {
    if (typeof type !== 'string') {
        if (Array.isArray(value)) {
            return '{' + value.map(item => cppLiteral(item, type.element)).join(', ') + '}';
        }
    } else if (type === 'ListNode*' || type === 'TreeNode*') {
        if (value === null) {
            return 'nullptr';
        }
        if (Array.isArray(value)) {
            const tree = type === 'TreeNode*';
            const items = value.map(item => tree && item === null ? 'std::nullopt' : cppLiteral(item, 'int'));
            return 'leetcode_examples::make_' + (tree ? 'tree' : 'list') + '({' + items.join(', ') + '})';
        }
    } else if (type === 'bool' && typeof value === 'boolean') {
        return String(value);
    } else if (type === 'std::string' && typeof value === 'string') {
        return cppString(value);
    } else if (type === 'char' && typeof value === 'string' && Buffer.byteLength(value) === 1) {
        return 'static_cast<char>(' + value.charCodeAt(0) + ')';
    } else if ((type === 'int' || type === 'long long' || type === 'double') &&
        value !== null && typeof value === 'object' && !Array.isArray(value)) {
        return cppNumber(value.number, type);
    }
    throw new Error('Example input does not match ' + cppTypeName(type));
}

function caseBody(parsed: Signature, input: string): string {
    const values = parseValues(input);
    if (values.length !== parsed.params.length) {
        throw new Error('Expected ' + parsed.params.length + ' arguments, got ' + values.length);
    }
    const args = values.map((_, index) => 'arg' + index);
    const declarations = args.map((arg, index) =>
        cppTypeName(parsed.params[index]) + ' ' + arg + ' = ' +
        cppLiteral(values[index].value, parsed.params[index]) + ';',
    );
    const call = 'sol.' + parsed.name + '(' + args.join(', ') + ')';
    let steps: string[];
    if (parsed.outputParam === undefined) {
        steps = ['leetcode_examples::write_json(out, ' + call + ');'];
    } else {
        const output = args[parsed.outputParam];
        steps = [call + ';', 'leetcode_examples::write_json(out, ' + output + ');'];
        if (parsed.prefixLengthFromReturn) {
            steps = [
                'const auto size = ' + call + ';',
                'if (size < 0 || static_cast<std::size_t>(size) > ' + output + '.size()) {' +
                    ' throw std::runtime_error("Return value is outside the output array"); }',
                output + '.resize(static_cast<std::size_t>(size));',
                steps[1],
            ];
        }
    }
    return [...declarations, 'Solution sol;', ...steps, 'return 0;'].join('\n');
}

function equivalent(actual: JsonValue, expected: JsonValue, type: CppType, order: Comparison): boolean {
    if (Array.isArray(actual) && Array.isArray(expected)) {
        if (actual.length !== expected.length) {
            return false;
        }
        const element = typeof type === 'object' ? type.element : 'int';
        if (order === 'ordered' || order === 'multiple-valid') {
            return actual.every((item, index) => equivalent(item, expected[index], element, 'ordered'));
        }
        const innerOrder = order === 'nested-unordered' ? order : 'ordered';
        const unmatched = [...expected];
        return actual.every(item => {
            const index = unmatched.findIndex(other => equivalent(item, other, element, innerOrder));
            if (index < 0) {
                return false;
            }
            unmatched.splice(index, 1);
            return true;
        });
    }
    if (actual !== null && expected !== null && typeof actual === 'object' && typeof expected === 'object' &&
        !Array.isArray(actual) && !Array.isArray(expected)) {
        if (type === 'double') {
            const a = Number(actual.number);
            const b = Number(expected.number);
            return Math.abs(a - b) <= 1e-5 * Math.max(1, Math.abs(b));
        }
        return actual.number === expected.number || (/^-?0$/.test(actual.number) && /^-?0$/.test(expected.number));
    }
    return actual === expected;
}

function compareOutput(example: LocalExample, actual: string, type: CppType): LocalResult {
    function singleValue(raw: string): JsonValue {
        const values = parseValues(raw);
        if (values.length !== 1) {
            throw new Error('Expected a single output value');
        }
        return values[0].value;
    }
    const base = { ...example, actual };
    if (!example.expected) {
        return { ...base, status: 'unchecked', detail: 'Expected output was unavailable in the statement.' };
    }
    try {
        const order = example.comparison ?? 'ordered';
        if (equivalent(singleValue(actual), singleValue(example.expected), type, order)) {
            return { ...base, status: 'passed' };
        }
        if (order === 'multiple-valid') {
            return { ...base, status: 'unchecked', detail: 'LeetCode may accept a different valid output.' };
        }
        return { ...base, status: 'failed' };
    } catch {
        return { ...base, status: 'unchecked', detail: 'LeetCode uses a format the local runner could not compare.' };
    }
}

function plainText(value: string): string {
    return value.replace(/[\x00-\x08\x0b\x0c\x0e-\x1f\x7f]/g, '');
}

function execute(file: string, args: string[], cwd: string, timeout: number, signal?: AbortSignal) {
    return new Promise<{ stdout: string; stderr: string }>((resolve, reject) => {
        execFile(file, args, { cwd, timeout, signal, maxBuffer: 1024 * 1024, killSignal: 'SIGKILL' },
            (error, stdout, stderr) => {
                if (error) {
                    const reason = error.killed ? 'Timed out after ' + timeout / 1000 + ' seconds.' : error.message;
                    reject(new Error(plainText(stderr || reason).trim(), { cause: error }));
                } else {
                    resolve({ stdout: plainText(stdout).trim(), stderr: plainText(stderr).trim() });
                }
            });
    });
}

export async function runExamples(options: RunOptions): Promise<LocalResult[]> {
    const parsed = signature(options.metadata);
    if (!parsed) {
        throw new Error('This problem uses a judge interface that the local runner does not support.');
    }
    if (!options.examples.length) {
        return [];
    }
    const directory = await mkdtemp(join(tmpdir(), 'leetcode-examples-'));
    try {
        const sourcePath = join(directory, 'solution.cpp');
        const driverPath = join(directory, 'driver.cpp');
        const runnerHeader = join(directory, 'runner.hpp');
        const binaryPath = join(directory, process.platform === 'win32' ? 'examples.exe' : 'examples');
        const outputPath = join(directory, 'result.json');
        const bodies: string[] = [];
        const perCaseErrors = new Map<number, string>();
        for (let index = 0; index < options.examples.length; index++) {
            try {
                bodies.push('case ' + index + ': {\n' + caseBody(parsed, options.examples[index].input) + '\n}');
            } catch (error) {
                perCaseErrors.set(index, error instanceof Error ? error.message : String(error));
            }
        }
        if (bodies.length) {
            const driver = [
                '#include "runner.hpp"', 'using namespace std;', '#include "solution.cpp"',
                'int main(int argc, char** argv) {',
                '    std::ofstream out(argv[2]);',
                '    try {',
                '        switch (std::stoi(argv[1])) {',
                ...bodies,
                '        }',
                '    } catch (const std::exception& error) { std::cerr << error.what(); }',
                '    return 1;',
                '}',
            ].join('\n');
            await Promise.all([
                writeFile(sourcePath, options.source, 'utf8'),
                writeFile(driverPath, driver, 'utf8'),
                writeFile(runnerHeader, await readFile(options.headerPath)),
            ]);
            const include = options.includeDirectory ? ['-I', options.includeDirectory] : [];
            await execute(options.compiler, ['-std=c++23', '-O2', ...include, driverPath, '-o', binaryPath],
                options.includeDirectory ?? directory, 30_000, options.signal);
        }
        const results: LocalResult[] = [];
        for (let index = 0; index < options.examples.length; index++) {
            options.signal?.throwIfAborted();
            const example = options.examples[index];
            try {
                const error = perCaseErrors.get(index);
                if (error) {
                    throw new Error(error);
                }
                const execution = await execute(binaryPath, [String(index), outputPath], directory, 4_000, options.signal);
                if ((await stat(outputPath)).size > 1024 * 1024) {
                    throw new Error('Example output exceeded 1 MB.');
                }
                const actual = plainText((await readFile(outputPath, 'utf8')).trim());
                const stdout = [execution.stdout, execution.stderr].filter(Boolean).join('\n');
                results.push({ ...compareOutput(example, actual, parsed.result), stdout: stdout || undefined });
            } catch (error) {
                options.signal?.throwIfAborted();
                results.push({ ...example, status: 'error', detail: error instanceof Error ? error.message : String(error) });
            }
        }
        return results;
    } finally {
        await rm(directory, { recursive: true, force: true });
    }
}
