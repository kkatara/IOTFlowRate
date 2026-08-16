# DESIGN.md — Flow2 Dashboard (Visual Brief)

Purpose: Translate PRODUCT.md into a concise design brief and tokens for the dashboard surface.

Surface: Web dashboard at `dashboard/index.html` (desktop primary, responsive to tablet/mobile)

Mode: Operate — prioritize scanability, readable numeric cards, clear alerting, and fast live charts.

Design tokens

## Colors

- `--color-up`: #0b8457 — upstream (primary success)
- `--color-down`: #1f6feb — downstream (primary info)
- `--color-alert`: #b00020 — alerts and critical states
- `--surface`: #ffffff — card and surface background
- `--muted`: #6b7280 — secondary text and muted UI elements
- `--bg`: #f5f7fa — app background

## Typography

- Font stack: system, Inter, -apple-system, 'Segoe UI', Roboto, 'Helvetica Neue', Arial
- Scale:
  - `--type-h1`: 20px / 24px line-height
  - `--type-body`: 14px / 20px
  - `--type-readout`: 28-32px (card numeric readouts)


Spacing & rhythm

- base: 8px; rhythm: 16px; cards use 12px inner padding; gaps between major groups: 16px

Tokens extracted from `dashboard/styles.css`

- Colors:
  - `--color-up`: #0b8457
  - `--color-down`: #1f6feb
  - `--color-alert`: #b00020
  - `--surface`: #ffffff
  - `--muted`: #6b7280
  - `--bg`: #f5f7fa

- Layout tokens:
  - `--radius`: 8px (card border radius)
  - `--gap`: 16px (primary gap between groups)
  - `.container max-width`: 1100px
  - `.container padding`: 16px
  - `.side width`: 260px

- Typography & sizes (from CSS):
  - Title: 20px (font-weight: 600)
  - Body/status text: 13-14px
  - Readout value: 28px (font-weight: 700)
  - Font stack: system-ui, -apple-system, 'Segoe UI', Roboto, 'Helvetica Neue', Arial

- Misc:
  - Card shadow: `0 1px 2px rgba(16,24,40,0.04)`
  - Canvas background and card background: `--surface` (#ffffff)

These tokens were auto-extracted from `dashboard/styles.css` to provide normative guidance for the Impeccable detector and downstream generators. Edit `DESIGN.md` if you prefer different token names or values.

## Components

- Top bar: product title on left; connection status on the right; small action area for settings.
- Readout cards: three cards (Upstream, Downstream, Alert) arranged horizontally on desktop, stacked on mobile. Numeric readouts use `--type-readout` and include unit label `L/min`.
- Chart region: wide area/line chart showing upstream & downstream traces for last 60s, with optional threshold overlay and tooltips.
- Events panel: recent events list with timestamps and an `Export CSV` action.

## Layout

- Desktop: main column for charts and cards; right-side column for events & controls (approx 260px).
- Mobile: stacked flow — topbar, cards, chart, events.

Accessibility

- Contrast: ensure text contrast >= 4.5:1 on cards
- Alerts: `aria-live="assertive"` on alert region
- Keyboard: controls focusable

Motion

- Chart updates: 150-250ms ease; alert card pulse on state change

Deliverables

- `dashboard/styles.css`: tokenized CSS
- Revised `dashboard/index.html` linking styles and improved layout
- Optional: small SVG icons for alert/connected states
