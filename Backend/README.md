# FLOWSTATE Backend (planned)

The cloud component will be a small authenticated HTTP service. The VST3 must never contain provider API keys.

Planned endpoint:
- `POST /v1/suggest`
- Request: `{ "line": "...", "style": "TRAP", "language": "RU+EN+MIXED", "task": "rhyme" }`
- Response: `{ "suggestions": [{ "text": "...", "tag": "..." }] }`

Next implementation step: add rate limiting, request validation, privacy notice, provider abstraction and an offline timeout. The plugin will keep local fallback suggestions available if the backend cannot be reached.
