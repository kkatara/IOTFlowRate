# PRODUCT.md — Flow2 Dashboard

<!-- impeccable:product-schema 1 -->

---
schema: impeccable.product.v1
schema_version: 1
schema_stamp: 2026-08-16
generated_by: agent
---

Name: Flow2 Dashboard

Brief: A local web dashboard that provides real-time monitoring of two inline water flow sensors (upstream and downstream) connected to an Arduino over USB serial. The dashboard's primary purpose is fast, accurate monitoring and alerting for possible leaks between sensors.

Mode: Operate (monitor and act quickly)

Primary audience: Home user (technical homeowner) and Engineer/Developer for testing and integration.

Key user goals:
- See live upstream and downstream flow rates (L/min) with 1s resolution.
- Immediately detect and surface possible leaks via a clear alert state.
- Review short history (last 60s) and export recent data.
- Recover gracefully from device disconnect/reconnect.

Constraints & assumptions:
- The Arduino communicates over USB serial; no device-side networking is assumed.
- Telemetry arrives as one JSON object per line at ~1s intervals.
- Preserve device truth: use existing unit `L/min` and sensor semantics.
- Target browsers: modern desktop Chrome/Edge; responsive to tablet.
- Privacy/security: local-only by default; user may run bridge on LAN.

Success metrics:
- Dashboard updates within 200ms of host receive.
- Alerts are prominent and accessible (aria-live).
- Dashboard recovers connection within 5s of device reconnect.

Primary deliverables:
- `dashboard/index.html` + `dashboard/styles.css` high-fidelity UI
- `bridge/bridge.py` host bridge (already added)
- `DESIGN.md` with tokens and visual brief

Notes: These values were inferred from project context; we can edit PRODUCT.md interactively if you want different names, audience, or behavior.

---

Positioning:
- Serve technical homeowners and engineers who need an easy-to-run, low-latency local dashboard for detecting water leaks and verifying sensor installations.

Operating Context:
- Primary: runs on a user's development PC or laptop, connecting to the Arduino over USB serial and served locally via the Python bridge.
- Secondary: can run on a Raspberry Pi (headless) on-site for continuous monitoring; dashboard accessible over LAN when the bridge host is configured for network access.

Evidence on hand:
- Arduino sketch: `Flow2.ino` producing JSON telemetry lines.
- Host bridge: `bridge/bridge.py` (Flask + Socket.IO) that forwards telemetry to the dashboard.
- Dashboard mockup: `dashboard/index.html`, `dashboard/styles.css` (initial design delivered).

Product Principles:
- Local-first: keep data local by default; users can opt to expose the bridge on LAN.
- Low-latency: prioritize timely updates and visible alerts (target <200ms host-to-UI latency).
- Clear feedback: immediate, accessible alerting and simple historical context for triage.
