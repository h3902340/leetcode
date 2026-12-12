import { setTimeout as delay } from "node:timers/promises";
import { parseRuntimeDiagnostic } from "./runtimeDiagnostic";

const origin = "https://leetcode.com";
const refFields = "questionFrontendId title titleSlug difficulty status";
const detailFields = `${refFields} questionId content metaData exampleTestcaseList codeSnippets { langSlug code }`;
const contestFields = "title titleSlug startTime duration userRegistered";

export interface Session {
    session: string;
    csrf: string;
}

export interface ProblemRef {
    id: string;
    slug: string;
    title: string;
    difficulty?: string;
    paidOnly?: boolean;
    status?: string;
    contestSlug?: string;
    tags?: string[];
}

export interface Problem extends ProblemRef {
    questionId: string;
    content: string;
    cpp: string;
    exampleInputs: string;
    exampleTestcaseList?: string[];
    metadata: string;
}

export interface DailyChallenge {
    date: string;
    problem: ProblemRef;
}

export interface Contest {
    slug: string;
    title: string;
    startTime: number;
    duration: number;
    registered?: boolean;
}

export interface Profile {
    username: string;
    solved: { difficulty: string; count: number }[];
    rating?: number;
    ranking?: number;
    attended?: number;
    realName?: string;
    about?: string;
    profileRanking?: number;
    streak?: number;
    activeDays?: number;
    recentAccepted?: { title: string; slug: string; time: number }[];
    contestHistory?: {
        title: string;
        time: number;
        rating: number;
        rank: number;
        solved: number;
        total: number;
    }[];
}

interface ProfileQueryResult {
    matchedUser: {
        username: string;
        submitStats: { acSubmissionNum: Profile["solved"] };
        profile?: { realName?: string | null; aboutMe?: string | null; ranking?: number | null } | null;
        userCalendar?: { streak?: number | null; totalActiveDays?: number | null } | null;
    } | null;
    userContestRanking: { rating: number | null; globalRanking: number | null; attendedContestsCount: number } | null;
    recentAcSubmissionList?: { title: string; titleSlug: string; timestamp: string }[] | null;
    userContestRankingHistory?: {
        attended: boolean;
        rating: number;
        ranking: number;
        problemsSolved: number;
        totalProblems: number;
        contest: { title: string; startTime: number };
    }[] | null;
}

export interface VerdictCase {
    label?: string;
    input?: string;
    expected?: string;
    actual?: string;
    stdout?: string;
    status?: "Passed" | "Failed";
}

export interface Verdict {
    state: string;
    status: string;
    id: string;
    runtime?: string;
    memory?: string;
    detail?: string;
    runtimeLocation?: ReturnType<typeof parseRuntimeDiagnostic>;
    input?: string;
    output?: string;
    expected?: string;
    passed?: number;
    total?: number;
    stdout?: string;
    cases?: VerdictCase[];
    retryAfterMs?: number;
}

export interface BrowseOptions {
    search?: string;
    difficulty?: "EASY" | "MEDIUM" | "HARD";
    skip?: number;
    limit?: number;
    tags?: string[];
}

interface QuestionNode {
    questionFrontendId?: string;
    questionId?: string;
    title: string;
    titleSlug: string;
    difficulty?: string;
    isPaidOnly?: boolean;
    paidOnly?: boolean;
    status?: string | null;
    topicTags?: { slug: string }[];
    content?: string | null;
    codeSnippets?: { langSlug: string; code: string }[] | null;
    exampleTestcases?: string | null;
    exampleTestcaseList?: string[] | null;
    metaData?: string | null;
}

interface ContestNode {
    title: string;
    titleSlug: string;
    startTime: number;
    duration: number;
    userRegistered?: boolean;
}

type JudgeText = string | string[];

export class PremiumProblemUnavailableError extends Error {
    constructor() {
        super("LeetCode did not return the problem statement. You may need a LeetCode Premium session.");
    }
}

interface JudgeResult {
    state?: string;
    status_code?: number;
    status_msg?: string;
    status_runtime?: string;
    status_memory?: string;
    full_compile_error?: string;
    compile_error?: string;
    full_runtime_error?: string;
    runtime_error?: string;
    last_testcase?: string;
    code_answer?: JudgeText;
    code_output?: JudgeText;
    expected_output?: JudgeText;
    expected_code_answer?: JudgeText;
    std_output?: JudgeText;
    std_output_list?: JudgeText;
    correct_answer?: boolean;
    compare_result?: string;
    total_correct?: number;
    total_testcases?: number;
}

class RequestError extends Error {
    constructor(message: string, readonly indeterminate = false, readonly retryAfterMs?: number) {
        super(message);
    }
}

export function isTransientReadError(error: unknown): boolean {
    return error instanceof RequestError && error.indeterminate && error.retryAfterMs === undefined;
}

function retryAfterMs(header: string | null): number {
    if (header) {
        const duration = /^\d+$/.test(header) ? Number(header) * 1000 : Date.parse(header) - Date.now();
        if (Number.isSafeInteger(duration) && duration > 0) return duration;
    }
    return 60_000;
}

function pathSlug(slug: string): string {
    if (!/^[a-z0-9]+(?:-[a-z0-9]+)*$/.test(slug)) {
        throw new Error("Enter a valid LeetCode slug.");
    }
    return slug;
}

function cookieValue(value: string): boolean {
    return typeof value === "string" && /^[\x21-\x7e]+$/.test(value) && !/[";,\\]/.test(value);
}

export function parseSession(input: string): Session {
    const values = new Map<string, string>();
    for (const cookie of input.trim().replace(/^cookie:\s*/i, "").split(";")) {
        const equals = cookie.indexOf("=");
        if (equals < 0) {
            continue;
        }
        const key = cookie.slice(0, equals).trim();
        if (key !== "LEETCODE_SESSION" && key !== "csrftoken") {
            continue;
        }
        if (values.has(key)) {
            throw new Error("Paste one LEETCODE_SESSION value and one csrftoken value.");
        }
        values.set(key, cookie.slice(equals + 1).trim());
    }
    const session = values.get("LEETCODE_SESSION");
    const csrf = values.get("csrftoken");
    if (!session || !csrf || !cookieValue(session) || !cookieValue(csrf)) {
        throw new Error("Paste LEETCODE_SESSION and csrftoken from your signed-in leetcode.com session.");
    }
    return { session, csrf };
}

function toRef(raw: QuestionNode, contestSlug?: string): ProblemRef {
    return {
        id: raw.questionFrontendId || raw.questionId || "",
        slug: pathSlug(raw.titleSlug),
        title: raw.title,
        difficulty: raw.difficulty
            ? raw.difficulty.charAt(0).toUpperCase() + raw.difficulty.slice(1).toLowerCase()
            : undefined,
        paidOnly: raw.isPaidOnly ?? raw.paidOnly,
        status: raw.status ?? undefined,
        contestSlug,
        tags: raw.topicTags?.map(tag => tag.slug),
    };
}

function toContest(raw: ContestNode, authenticated: boolean): Contest {
    return {
        slug: pathSlug(raw.titleSlug),
        title: raw.title,
        startTime: raw.startTime,
        duration: raw.duration,
        registered: authenticated ? raw.userRegistered : undefined,
    };
}

function submissionId(id: unknown): string {
    const value = typeof id === "number" || typeof id === "string" ? String(id) : "";
    // LeetCode run IDs include a fractional timestamp, e.g. runcode_1627219627.5662382_EI7iasnhLm.
    return /^[A-Za-z0-9][A-Za-z0-9_.-]{0,127}$/.test(value) ? value : "";
}

function judgeText(value?: JudgeText): string | undefined {
    return Array.isArray(value) ? value.join("\n") : value || undefined;
}

function runCases(result: JudgeResult, comparison: string | undefined, runInput?: string,
    caseInputs?: readonly string[]): VerdictCase[] | undefined {
    const actual = result.code_answer ?? result.code_output;
    const expected = result.expected_code_answer ?? result.expected_output;
    const stdout = result.std_output_list ?? result.std_output;
    const lengths = [actual, expected, stdout]
        .filter((value): value is string[] => Array.isArray(value) && value.length > 0)
        .map(value => value.length);
    const count = caseInputs?.length || comparison?.length || Math.max(0, ...lengths);
    // Output arrays and comparison bits are ordered by testcase. If the judge
    // reports conflicting lengths, keep the aggregate output rather than
    // associating an incomplete response with the wrong input.
    if (!count || (result.total_testcases && result.total_testcases !== count)
        || lengths.some(length => length !== count)
        || (comparison && comparison.length !== count)
        || (count > 1 && lengths.length === 0 && !comparison)) return undefined;

    const at = (value: JudgeText | undefined, index: number): string | undefined => {
        const item = Array.isArray(value) ? value[index] : count === 1 ? value : undefined;
        return typeof item === "string" ? item : undefined;
    };
    const caseStatus = (index: number): VerdictCase["status"] => {
        if (comparison) return comparison[index] === "1" ? "Passed" : "Failed";
        if (result.correct_answer === true) return "Passed";
        const knownSingleCase = caseInputs?.length === 1 || result.total_testcases === 1;
        return knownSingleCase && result.correct_answer === false ? "Failed" : undefined;
    };
    const singleInput = result.last_testcase || (result.total_testcases === 1 ? runInput : undefined);
    return Array.from({ length: count }, (_, index) => ({
        input: caseInputs?.[index] ?? (count === 1 ? singleInput : undefined),
        actual: at(actual, index),
        expected: at(expected, index),
        stdout: at(stdout, index) || undefined,
        status: caseStatus(index),
    }));
}

function submissionCases(result: JudgeResult, status: string): VerdictCase[] | undefined {
    if (!result.last_testcase || /^Accepted$/i.test(status)) return undefined;
    return [{
        label: "Reported case",
        input: result.last_testcase,
        actual: judgeText(result.code_output ?? result.code_answer),
        expected: judgeText(result.expected_output ?? result.expected_code_answer),
        stdout: judgeText(result.std_output) || undefined,
        status: /^Wrong Answer$|Exceeded$|^Runtime Error$/i.test(status) ? "Failed" : undefined,
    }];
}

function verdict(result: JudgeResult, id: string, runInput?: string, caseInputs?: readonly string[]): Verdict {
    const statusByCode: Record<number, string> = {
        10: "Accepted",
        11: "Wrong Answer",
        12: "Memory Limit Exceeded",
        13: "Output Limit Exceeded",
        14: "Time Limit Exceeded",
        15: "Runtime Error",
        20: "Compile Error",
    };
    let status = result.status_msg || statusByCode[result.status_code ?? 0] || "Unknown verdict";
    const comparison = typeof result.compare_result === "string" && /^[01]+$/.test(result.compare_result)
        ? result.compare_result : undefined;
    const testRun = runInput !== undefined || id.startsWith("runcode_");
    if (testRun && status.toLowerCase() === "accepted") {
        if (result.correct_answer === false || comparison?.includes("0")) {
            status = "Wrong Answer";
        } else if (result.correct_answer !== true && !comparison) {
            status = "Run completed";
        }
    }
    const hasText = (value: unknown): value is string => typeof value === "string" && value.length > 0;
    const [fullRuntime, shortRuntime] = [result.full_runtime_error, result.runtime_error].filter(hasText);
    return {
        state: result.state ?? "SUCCESS",
        status,
        id,
        runtime: result.status_runtime,
        memory: result.status_memory,
        detail: [result.full_compile_error, result.compile_error, fullRuntime].find(hasText),
        runtimeLocation: /^runtime error$/i.test(status.trim())
            ? parseRuntimeDiagnostic(fullRuntime ?? "") ?? parseRuntimeDiagnostic(shortRuntime ?? "")
            : undefined,
        input: result.last_testcase || runInput,
        output: judgeText(result.code_answer ?? result.code_output),
        expected: judgeText(result.expected_code_answer ?? result.expected_output),
        passed: result.total_correct ?? comparison?.replace(/0/g, "").length,
        total: result.total_testcases ?? comparison?.length,
        stdout: judgeText(result.std_output_list ?? result.std_output),
        cases: testRun ? runCases(result, comparison, runInput, caseInputs) : submissionCases(result, status),
    };
}

export class LeetCodeClient {
    constructor(private readonly session?: Session) {}

    private async request<T>(
        path: string,
        context: string,
        authenticated = false,
        body?: unknown,
        referer = "/",
        signal?: AbortSignal,
    ): Promise<T> {
        const url = new URL(path, origin);
        if (url.origin !== origin) {
            throw new Error("LeetCode requests must use leetcode.com.");
        }
        const headers: Record<string, string> = { "Accept": "application/json" };
        const session = authenticated ? this.session : undefined;
        if (session) {
            if (!cookieValue(session.session) || !cookieValue(session.csrf)) {
                throw new Error("Import your LeetCode session again.");
            }
            headers.Cookie = `LEETCODE_SESSION=${session.session}; csrftoken=${session.csrf}`;
            headers["Cache-Control"] = "no-store";
            headers["x-csrftoken"] = session.csrf;
        }
        if (body !== undefined) {
            headers["Content-Type"] = "application/json";
            headers.Origin = origin;
            headers.Referer = new URL(referer, origin).href;
        }
        const timeout = AbortSignal.timeout(15_000);
        const requestSignal = signal ? AbortSignal.any([signal, timeout]) : timeout;
        if (signal?.aborted) {
            throw new Error(`${context} was canceled.`);
        }
        let response: Response;
        try {
            response = await fetch(url, {
                method: body === undefined ? "GET" : "POST",
                headers,
                body: body === undefined ? undefined : JSON.stringify(body),
                signal: requestSignal,
                redirect: "manual",
            });
        } catch {
            const message = signal?.aborted ? "was canceled"
                : timeout.aborted ? "timed out" : "could not connect to LeetCode";
            throw new RequestError(`${context} ${message}.`, true);
        }

        if (response.status === 403 && response.headers.get("cf-mitigated") === "challenge") {
            throw new RequestError(`${context} was blocked by a LeetCode browser challenge.`);
        }
        if (response.status === 401 || response.status === 403 || response.status === 302 || response.status === 303) {
            const guidance = session ? " Check that your LeetCode session is valid and has access." : "";
            throw new RequestError(`${context} was denied by LeetCode (${response.status}).${guidance}`);
        }
        if (response.status === 429) {
            throw new RequestError(`${context} was rate limited by LeetCode. Wait before trying again.`,
                false, retryAfterMs(response.headers.get("Retry-After")));
        }
        if (!response.ok) {
            const retryAfter = body === undefined && response.status === 503 ? response.headers.get("Retry-After") : null;
            throw new RequestError(`${context} failed with HTTP ${response.status}.`, response.status >= 500,
                retryAfter === null ? undefined : retryAfterMs(retryAfter));
        }

        try {
            return await response.json() as T;
        } catch {
            throw new RequestError(`${context} returned an unreadable response from LeetCode.`, true);
        }
    }

    private async graph<T>(
        query: string,
        variables: Record<string, unknown>,
        context: string,
        authenticated = false,
        signal?: AbortSignal,
    ): Promise<T> {
        const params = new URLSearchParams({ query, variables: JSON.stringify(variables) });
        const data = await this.request<{
            data?: T | null;
            errors?: { message?: string }[];
        }>(`/graphql/?${params}`, context, authenticated, undefined, "/", signal);
        if (data?.errors?.length || !data?.data) {
            const errors = data?.errors?.map(error => error.message ?? "") ?? [];
            if (errors.some(message => /not authenticated|authentication required|login required/i.test(message))) {
                throw new Error(`${context} requires a valid LeetCode session.`);
            }
            if (errors.some(message => /user does not exist/i.test(message))) {
                throw new Error("LeetCode could not find that username.");
            }
            if (errors.some(message => /Contest matching query does not exist/i.test(message))) {
                throw new Error("LeetCode could not find that contest.");
            }
            if (errors.some(message => /not registered|register.*contest/i.test(message))) {
                throw new Error("LeetCode requires you to register for this contest to access the problem.");
            }
            throw new Error(`${context} is currently unavailable from LeetCode.`);
        }
        return data.data;
    }

    async browse(options: BrowseOptions = {}, signal?: AbortSignal): Promise<{ problems: ProblemRef[]; total: number }> {
        const { search, difficulty, skip = 0, limit = 50, tags } = options;
        const filters = { searchKeywords: search || undefined, difficulty, tags };
        const { questionList } = await this.graph<{ questionList: { totalNum: number; data: QuestionNode[] } }>(`
            query WorkspaceBrowse($skip: Int, $limit: Int, $filters: QuestionListFilterInput) {
                questionList(categorySlug: "algorithms", skip: $skip, limit: $limit, filters: $filters) {
                    totalNum
                    data { ${refFields} isPaidOnly topicTags { slug } }
                }
            }`, { skip, limit, filters }, "Problem search", true, signal);
        return { problems: questionList.data.map(question => toRef(question)), total: questionList.totalNum };
    }

    async problemsById(ids: readonly string[]): Promise<ProblemRef[]> {
        const matches: ProblemRef[] = [];
        const batchSize = 12;
        for (let start = 0; start < ids.length; start += batchSize) {
            const batch = ids.slice(start, start + batchSize);
            const names = batch.map((_, i) => `problem${i}`);
            const parameters = names.map(name => `$${name}: QuestionListFilterInput`).join(", ");
            const variables = Object.fromEntries(names.map((name, i) => [name, { searchKeywords: batch[i] }]));
            const selections = names.map(name => `
                ${name}: questionList(categorySlug: "algorithms", skip: 0, limit: 10, filters: $${name}) {
                    data { ${refFields} isPaidOnly }
                }`).join("\n");
            const result = await this.graph<Record<string, { data: QuestionNode[] } | null>>(
                `query WorkspaceProblemsById(${parameters}) { ${selections} }`,
                variables, "Legacy Recheck problem lookup", true,
            );
            names.forEach((name, i) => {
                const problem = result[name]?.data.find(item => item.questionFrontendId === batch[i]);
                if (problem) matches.push(toRef(problem));
            });
        }
        return matches;
    }

    async latestAcceptedSubmissionIds(slugs: readonly string[], username: string): Promise<Map<string, string>> {
        const accepted = new Map<string, string>();
        if (!slugs.length) return accepted;
        this.requireSession();
        const uniqueSlugs = [...new Set(slugs.map(pathSlug))];
        const batchSize = 12;
        for (let start = 0; start < uniqueSlugs.length; start += batchSize) {
            const batch = uniqueSlugs.slice(start, start + batchSize);
            const names = batch.map((_, i) => `problem${i}` as const);
            const parameters = names.map(name => `$${name}: String!`).join(", ");
            const variables = Object.fromEntries(names.map((name, i) => [name, batch[i]]));
            const selections = names.map(name => `
                ${name}: questionSubmissionList(questionSlug: $${name}, offset: 0, limit: 1, status: 10) {
                    submissions { id statusDisplay }
                }`).join("\n");
            const result = await this.graph<{ userStatus?: { isSignedIn?: boolean; username?: string } } & Record<`problem${number}`, {
                submissions?: { id?: unknown; statusDisplay?: unknown }[] | null;
            } | null>>(`query WorkspaceLatestAccepted(${parameters}) { userStatus { isSignedIn username } ${selections} }`,
                variables, "Accepted submission lookup", true);
            if (!result.userStatus?.isSignedIn || result.userStatus.username?.toLowerCase() !== username.toLowerCase()) {
                throw new Error("The signed-in LeetCode account does not match the recheck.");
            }
            names.forEach((name, i) => {
                const submissions = result[name]?.submissions;
                const latest = Array.isArray(submissions) ? submissions[0] : undefined;
                if (typeof latest?.statusDisplay !== "string" || latest.statusDisplay.trim().toLowerCase() !== "accepted") return;
                const rawId = latest.id;
                const id = typeof rawId === "string" || (typeof rawId === "number" && Number.isSafeInteger(rawId))
                    ? String(rawId) : "";
                if (/^[1-9]\d{0,127}$/.test(id)) accepted.set(batch[i], id);
            });
        }
        return accepted;
    }

    async daily(): Promise<ProblemRef & { dailyCompleted: boolean }> {
        const result = await this.graph<{
            activeDailyCodingChallengeQuestion: { question: QuestionNode | null; userStatus: string | null } | null;
        }>(`
            query WorkspaceDaily {
                activeDailyCodingChallengeQuestion {
                    userStatus
                    question { ${refFields} isPaidOnly }
                }
            }`, {}, "The daily problem", true);
        const challenge = result.activeDailyCodingChallengeQuestion;
        if (!challenge?.question) {
            throw new Error("LeetCode did not return a daily problem.");
        }
        return { ...toRef(challenge.question), dailyCompleted: challenge.userStatus === "Finish" };
    }

    async dailyCalendar(month: string): Promise<DailyChallenge[]> {
        const parts = /^(\d{4})-(0[1-9]|1[0-2])$/.exec(month);
        if (!parts || Number(parts[1]) < 1) {
            throw new Error("Choose a valid calendar month.");
        }
        const { dailyCodingChallengeV2 } = await this.graph<{
            dailyCodingChallengeV2: { challenges: { date: string; userStatus?: string; question: QuestionNode | null }[] } | null;
        }>(`
            query WorkspaceDailyCalendar($year: Int!, $month: Int!) {
                dailyCodingChallengeV2(year: $year, month: $month) {
                    challenges { date userStatus question { ${refFields} isPaidOnly } }
                }
            }`, { year: Number(parts[1]), month: Number(parts[2]) }, "The daily challenge calendar", true);
        const today = new Date().toISOString().slice(0, 10);
        return (dailyCodingChallengeV2?.challenges ?? []).flatMap(challenge => {
            if (!challenge.question || !challenge.date.startsWith(`${month}-`) || challenge.date > today) {
                return [];
            }
            const problem = toRef(challenge.question);
            if (challenge.userStatus === "Finish") problem.status = "ac";
            return [{ date: challenge.date, problem }];
        });
    }

    async studyPlan(slug: string): Promise<{ title: string; problems: ProblemRef[] }> {
        const result = await this.graph<{
            studyPlanV2Detail: { name: string; planSubGroups: { questions: QuestionNode[] }[] } | null;
        }>(`
            query WorkspaceStudyPlan($slug: String!) {
                studyPlanV2Detail(planSlug: $slug) {
                    name
                    planSubGroups { questions { ${refFields} paidOnly } }
                }
            }`, { slug: pathSlug(slug) }, "The study plan", true);
        const plan = result.studyPlanV2Detail;
        if (!plan) {
            throw new Error("LeetCode did not return that study plan.");
        }
        return {
            title: plan.name,
            problems: plan.planSubGroups.flatMap(group => group.questions.map(question => toRef(question))),
        };
    }

    async problem(ref: Pick<ProblemRef, "slug" | "contestSlug">, signal?: AbortSignal): Promise<Problem> {
        const slug = pathSlug(ref.slug);
        let raw: QuestionNode | null;
        if (ref.contestSlug) {
            this.requireSession();
            const contest = pathSlug(ref.contestSlug);
            const result = await this.graph<{ contestQuestion: { question: QuestionNode } | null }>(`
                query WorkspaceContestProblem($contest: String!, $slug: String!) {
                    contestQuestion(contestSlug: $contest, questionSlug: $slug) {
                        question { ${detailFields} }
                    }
                }`, { contest, slug }, "The contest problem", true, signal);
            raw = result.contestQuestion?.question ?? null;
        } else {
            const result = await this.graph<{ question: QuestionNode | null }>(`
                query WorkspaceProblem($slug: String!) {
                    question(titleSlug: $slug) { ${detailFields} exampleTestcases isPaidOnly }
                }`, { slug }, "The problem", true, signal);
            raw = result.question;
        }
        if (!raw?.questionId || !raw.content) {
            if (raw?.isPaidOnly) throw new PremiumProblemUnavailableError();
            throw new Error("LeetCode did not return the problem statement.");
        }
        const cpp = raw.codeSnippets?.find(snippet => snippet.langSlug === "cpp")?.code ?? "";
        return {
            ...toRef({ ...raw, titleSlug: slug }, ref.contestSlug),
            questionId: raw.questionId,
            content: raw.content,
            cpp,
            exampleInputs: raw.exampleTestcases || raw.exampleTestcaseList?.join("\n") || "",
            exampleTestcaseList: raw.exampleTestcaseList ?? undefined,
            metadata: raw.metaData ?? "",
        };
    }

    async profile(username: string): Promise<Profile> {
        if (!/^[A-Za-z0-9_.-]{1,80}$/.test(username)) {
            throw new Error("Enter a valid LeetCode username.");
        }
        const basicUserFields = "username submitStats { acSubmissionNum { difficulty count } }";
        const rankingQuery = "userContestRanking(username: $username) { rating globalRanking attendedContestsCount }";
        const context = "The profile";
        let data: ProfileQueryResult;
        try {
            data = await this.graph<ProfileQueryResult>(`
            query WorkspaceProfile($username: String!) {
                matchedUser(username: $username) {
                    ${basicUserFields}
                    profile { realName aboutMe ranking }
                    userCalendar { streak totalActiveDays }
                }
                ${rankingQuery}
                recentAcSubmissionList(username: $username, limit: 12) { title titleSlug timestamp }
                userContestRankingHistory(username: $username) {
                    attended rating ranking problemsSolved totalProblems
                    contest { title startTime }
                }
            }`, { username }, context);
        } catch (error) {
            // Optional fields can disappear or fail for an individual profile.
            // Keep the overview available through the original, smaller query.
            if (!(error instanceof Error) || error.message !== `${context} is currently unavailable from LeetCode.`) throw error;
            data = await this.graph<ProfileQueryResult>(`
                query WorkspaceProfileOverview($username: String!) {
                    matchedUser(username: $username) { ${basicUserFields} }
                    ${rankingQuery}
                }`, { username }, context);
        }
        const { matchedUser, userContestRanking, recentAcSubmissionList, userContestRankingHistory } = data;
        if (!matchedUser) {
            throw new Error("LeetCode could not find that username.");
        }
        const recentAccepted = recentAcSubmissionList
            ?.map(({ title, titleSlug, timestamp }) => ({ title, slug: titleSlug, time: Number(timestamp) }))
            .filter(item => item.time > 0 && Number.isFinite(item.time) && /^[a-z0-9]+(?:-[a-z0-9]+)*$/.test(item.slug))
            .sort((a, b) => b.time - a.time);
        const contestHistory = userContestRankingHistory
            ?.filter(event => event.attended && event.contest && Number.isFinite(event.contest.startTime))
            .map(event => ({
                title: event.contest.title,
                time: event.contest.startTime,
                rating: event.rating,
                rank: event.ranking,
                solved: event.problemsSolved,
                total: event.totalProblems,
            }))
            .sort((a, b) => a.time - b.time);
        return {
            username: matchedUser.username,
            solved: matchedUser.submitStats.acSubmissionNum,
            rating: userContestRanking?.rating || undefined,
            ranking: userContestRanking?.globalRanking || undefined,
            attended: userContestRanking?.attendedContestsCount,
            realName: matchedUser.profile?.realName?.trim() || undefined,
            about: matchedUser.profile?.aboutMe?.trim() || undefined,
            profileRanking: matchedUser.profile?.ranking || undefined,
            streak: matchedUser.userCalendar?.streak ?? undefined,
            activeDays: matchedUser.userCalendar?.totalActiveDays ?? undefined,
            recentAccepted,
            contestHistory,
        };
    }

    async signedInUser(): Promise<string | undefined> {
        if (!this.session) {
            return undefined;
        }
        const { userStatus } = await this.graph<{ userStatus: { isSignedIn: boolean; username: string } }>(`
            query WorkspaceUser { userStatus { isSignedIn username } }
        `, {}, "Session verification", true);
        return userStatus.isSignedIn ? userStatus.username : undefined;
    }

    async contests(): Promise<Contest[]> {
        const { allContests } = await this.graph<{ allContests: ContestNode[] }>(`
            query WorkspaceContests { allContests { ${contestFields} } }
        `, {}, "The contest list", true);
        return allContests.map(contest => toContest(contest, !!this.session));
    }

    async contest(slug: string): Promise<{ contest: Contest; problems: ProblemRef[] }> {
        const { contest } = await this.graph<{ contest: (ContestNode & { questions: QuestionNode[] }) | null }>(`
            query WorkspaceContest($slug: String!) {
                contest(titleSlug: $slug) {
                    ${contestFields}
                    questions { questionId title titleSlug }
                }
            }
        `, { slug: pathSlug(slug) }, "The contest", true);
        if (!contest) {
            throw new Error("LeetCode could not find that contest.");
        }
        return {
            contest: toContest(contest, !!this.session),
            problems: contest.questions.map(question => toRef(question, contest.titleSlug)),
        };
    }

    async submit(problem: Problem, code: string, signal?: AbortSignal, onJudgeId?: (id: string) => Promise<void>): Promise<Verdict> {
        return this.judge(problem, code, undefined, signal, undefined, onJudgeId);
    }

    async run(problem: Problem, code: string, input: string, signal?: AbortSignal,
        caseInputs?: readonly string[]): Promise<Verdict> {
        return this.judge(problem, code, input, signal, caseInputs);
    }

    private requireSession(): void {
        if (!this.session) {
            throw new Error("Sign in to your LeetCode account from VS Code first.");
        }
    }

    private async judge(problem: Problem, code: string, input?: string, signal?: AbortSignal,
        caseInputs?: readonly string[], onJudgeId?: (id: string) => Promise<void>): Promise<Verdict> {
        this.requireSession();
        if (!/^\d+$/.test(problem.questionId)) {
            throw new Error("The problem is missing its LeetCode judge ID. Open it from the LeetCode sidebar.");
        }
        if (!code.trim()) {
            throw new Error("The solution is empty.");
        }
        const slug = pathSlug(problem.slug);
        const contest = problem.contestSlug ? pathSlug(problem.contestSlug) : undefined;
        const problemPath = `/problems/${slug}/`;
        const referer = contest ? `/contest/${contest}${problemPath}` : problemPath;
        const endpoint = contest ? `/contest/api/${contest}${problemPath}` : problemPath;
        const submit = input === undefined;
        const context = submit ? "Submission" : "LeetCode test run";
        const action = submit ? "submit" : "interpret_solution";
        let response: Record<string, unknown> | null;
        try {
            response = await this.request<typeof response>(`${endpoint}${action}/`, context, true, {
                lang: "cpp",
                question_id: problem.questionId,
                typed_code: code,
                ...(submit && contest ? { questionSlug: slug } : {}),
                ...(submit ? {} : { data_input: input }),
            }, referer, signal);
        } catch (error) {
            if (submit && error instanceof RequestError && error.indeterminate) {
                throw new Error(`${error.message} Check your LeetCode submission history before submitting again.`);
            }
            throw error;
        }
        const receivedId = submit ? response?.submission_id : response?.interpret_id;
        const id = submissionId(receivedId);
        if (!id) {
            const throttled = [response?.error, response?.message, response?.detail, response?.status_msg]
                .some(value => typeof value === "string" && /rate.limit|too\s+(?:many (?:requests|submissions)|fast|frequent|often|quickly|soon)/i.test(value));
            if (throttled) throw new RequestError(`${context} was rate limited by LeetCode. Wait before trying again.`,
                false, retryAfterMs(null));
            const nextStep = submit ? " Check your LeetCode submission history before submitting again." : "";
            const issue = receivedId == null ? "no judge ID" : "a judge ID in an unrecognized format";
            const fields = ["interpret_id", "submission_id", "error", "errors", "status", "status_msg", "message", "detail"]
                .filter(key => response && Object.hasOwn(response, key))
                .map(key => `${key}: ${response?.[key] === null ? "null" : typeof response?.[key]}`);
            const summary = fields.length ? fields.join(", ") : "no known judge fields";
            throw new Error(`${context} returned ${issue}.${nextStep}\nJudge response fields: ${summary}`);
        }
        if (onJudgeId) await onJudgeId(id);
        return this.waitForVerdict(id, input, signal, caseInputs);
    }

    async checkVerdict(id: string, signal?: AbortSignal): Promise<Verdict> {
        this.requireSession();
        if (!submissionId(id)) {
            throw new Error("Enter a valid LeetCode submission ID.");
        }
        return this.waitForVerdict(id, undefined, signal);
    }

    private async waitForVerdict(id: string, runInput?: string, signal?: AbortSignal,
        caseInputs?: readonly string[]): Promise<Verdict> {
        const deadline = Date.now() + 60_000;
        const pending = (detail: string, retryAfterMs?: number): Verdict =>
            ({ state: "PENDING", status: "Verdict pending", id, detail, retryAfterMs });
        try {
            while (Date.now() < deadline) {
                const result = await this.request<JudgeResult>(
                    `/submissions/detail/${id}/check/`, "Verdict check", true, undefined, "/", signal,
                );
                if (result?.state === "SUCCESS" || result?.state === "FAILURE") {
                    return verdict(result, id, runInput, caseInputs);
                }
                await delay(1_500, undefined, { signal });
            }
        } catch (error) {
            const brief = signal?.aborted ? "Stopped waiting for LeetCode." : (error as Error).message;
            return pending(`${brief} LeetCode already returned judge ID ${id}.`,
                error instanceof RequestError ? error.retryAfterMs : undefined);
        }
        return pending(`LeetCode is still judging ID ${id}.`);
    }
}
