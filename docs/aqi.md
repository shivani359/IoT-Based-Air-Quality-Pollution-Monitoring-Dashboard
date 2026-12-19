# AQI from PM2.5

Linear interpolation between breakpoints:

    AQI = (I_hi - I_lo) / (C_hi - C_lo) * (C - C_lo) + I_lo

| PM2.5 (µg/m³) | AQI | Category |
|---|---|---|
| 0 - 12.0 | 0 - 50 | Good |
| 12.1 - 35.4 | 51 - 100 | Moderate |
| 35.5 - 55.4 | 101 - 150 | Unhealthy for sensitive groups |
| 55.5 - 150.4 | 151 - 200 | Unhealthy |
| 150.5 - 250.4 | 201 - 300 | Very unhealthy |
| 250.5 - 500.4 | 301 - 500 | Hazardous |

These are the US EPA breakpoints (pre-2024 revision). India's NAQI uses different bands; swap the table in `node-red/flow.json` and `dashboard-demo/index.html` if you want NAQI.
