const ratingSource = "https://raw.githubusercontent.com/zerotrac/leetcode_problem_rating/main/data.json";
const cacheDuration = 5 * 60_000;
const retryDelay = 30_000;
const requestTimeout = 8_000;

type RatingSnapshot = Readonly<Record<string, number>>;

export class ProblemRatings {
    private ratings: RatingSnapshot = Object.freeze({});
    private freshUntil = 0;
    private retryAfter = 0;
    private pending?: Promise<RatingSnapshot>;

    get(force = false): Promise<RatingSnapshot> {
        if (this.pending) {
            return this.pending;
        }
        const now = Date.now();
        if (now < this.retryAfter || (!force && now < this.freshUntil)) {
            return Promise.resolve(this.ratings);
        }
        this.retryAfter = now + retryDelay;
        this.pending = this.refresh().finally(() => { this.pending = undefined; });
        return this.pending;
    }

    private async refresh(): Promise<RatingSnapshot> {
        try {
            const response = await fetch(ratingSource, {
                headers: { Accept: "application/json" },
                signal: AbortSignal.timeout(requestTimeout),
            });
            if (response.ok) {
                const data: unknown = await response.json();
                const ratings = parseRatings(data);
                if (ratings) {
                    this.ratings = ratings;
                    this.freshUntil = Date.now() + cacheDuration;
                }
            }
        } catch {
            // The problem lists can use the previous ratings when the source is unavailable.
        }
        return this.ratings;
    }
}

function parseRatings(data: unknown): RatingSnapshot | undefined {
    if (!Array.isArray(data)) {
        return undefined;
    }
    const entries: [string, number][] = [];
    for (const row of data) {
        const slug: unknown = row?.TitleSlug;
        const rating: unknown = row?.Rating;
        const rounded = typeof rating === "number" ? Math.round(rating) : NaN;
        if (typeof slug === "string" && /^[a-z0-9]+(?:-[a-z0-9]+)*$/.test(slug)
            && Number.isSafeInteger(rounded) && rounded > 0) {
            entries.push([slug, rounded]);
        }
    }
    return entries.length ? Object.freeze(Object.fromEntries(entries)) : undefined;
}
