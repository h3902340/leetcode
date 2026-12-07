import sanitizeHtml from "sanitize-html";

export function statementHtml(content: string): string {
  return sanitizeHtml(content, {
    allowedTags: [...sanitizeHtml.defaults.allowedTags, "img", "sup", "sub", "kbd", "del", "input"],
    allowedAttributes: {
      a: ["href", "title"],
      img: ["src", "alt", "title", "width", "height"],
      input: ["type", "disabled", "checked"]
    },
    allowedSchemes: ["https"],
    allowProtocolRelative: false,
    transformTags: {
      a: (tagName, attribs): sanitizeHtml.Tag => {
        try {
          const url = new URL(attribs.href, "https://leetcode.com/");
          if (url.origin === "https://leetcode.com" && !url.username && !url.password) {
            return { tagName, attribs: { href: url.href } };
          }
        } catch {}
        return { tagName: "span", attribs: {} };
      },
      input: () => ({ tagName: "span", attribs: {} })
    }
  });
}
