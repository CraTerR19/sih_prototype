# 🌊 TIDE — Trusted Intelligent Digital Ecosystem Registry
### Smart India Hackathon Presentation Content
**Ministry:** Ministry of Earth Sciences (MoES) | **Domain:** Blue Carbon / Coastal Ecosystem MRV  
**Team:** 6 Members | **Project Type:** Full-Stack Prototype with AI, Blockchain, GIS & IoT

---

## 1. Problem Statement

### What Problem Are We Solving?

India's coastal ecosystems — mangroves, seagrass meadows, and tidal salt marshes — store up to **10× more carbon per hectare** than terrestrial rainforests. Yet the systems designed to credit this storage are fundamentally broken:

| Problem | Real-world impact |
|---|---|
| **Verification gaps** | Field surveys happen infrequently (annually or less). Ecosystems can degrade *between* cycles without anyone knowing. |
| **Static credits** | Once minted, a carbon credit stays tradable even if the mangrove backing it has been cleared or damaged. |
| **Opaque uncertainty** | Carbon stock estimates carry real statistical uncertainty that is hidden from buyers and regulators. |
| **Data silos** | Satellite data, IoT sensors, and community field reports live in disconnected systems with no shared audit trail. |
| **Community exclusion** | Local fisherfolk and coastal communities who best observe the ecosystem are treated as passive beneficiaries, not verification stakeholders. |
| **No tamper-evident ledger** | There is no shared, cross-party, immutable record of monitoring events, credit status, or degradation incidents. |

### National Context

- India's mangrove cover: **4,991.68 km²** *(India State of Forest Report 2023)*
- **MISHTI** (Mangrove Initiative for Shoreline Habitats & Tangible Incomes) — launched by MoEFCC 2023 — targets ~540 km² of coastal restoration across 9 states.
- There is currently **no continuous, automated digital MRV layer** for programs like MISHTI that can link real-world ecosystem health to carbon credit validity in real time.

> **TIDE is designed to be that missing layer.**

---

## 2. Proposed Solution

### TIDE — Trusted Intelligent Digital Ecosystem Registry

TIDE introduces the concept of **Living Carbon Credits**: carbon credits whose blockchain status is *continuously and automatically* tied to the real-world health of the ecosystem that backs them — not a one-time certification.

> *"We do not tokenize a one-time claim about a wetland. We maintain an auditable claim whose validity dynamically changes with the wetland."*

### Core Innovation: The Living Credit

A TIDE credit is **not** a static token. It is a living asset with an on-chain state machine:

```
PROPOSED → ACTIVE → FROZEN → REVERIFIED or REVOKED
                       ↑
              (triggered automatically by
               AI + satellite + IoT + community data)
```

- When ecosystem health is confirmed → credits are **ACTIVE** (tradeable)
- When degradation is detected → credits are **FROZEN** automatically (transfers blocked on-chain)
- When reverification confirms recovery → credits become **REVERIFIED** (active again)
- When permanent loss is confirmed → credits are **REVOKED** and burned forever

### What Makes This Different from Every Other "Carbon Token" Hackathon Project

Most projects: **Mint once. Hope for the best.**  
TIDE: **Monitor continuously. React automatically.**

---

## 3. Technical Architecture

### System Overview

```
         BLUE CARBON PROJECT REGISTRATION
              (GPS polygon boundary, Area Ha)
                          │
                          ▼
             ┌─────────────────────────┐
             │   DIGITAL CARBON TWIN    │  ← Time-versioned state history
             └────────────┬─────────────┘
       ┌──────────────────┼──────────────────┐
       ▼                  ▼                   ▼
 IoT Edge Data     Sentinel-2 Satellite  Community Field Reports
 (Salinity, pH,    (NDVI, Change         (Geotagged photos +
  Temp, Soil)       Detection)            IPFS CID verification)
       │                  │                   │
       └──────────────────┼───────────────────┘
                          ▼
             DATA FUSION + VALIDATION
           (Sensor Trust Score, Spatial &
            Temporal Consistency Checks)
                          ▼
               ┌─────────────────────┐
               │     AI/ML ENGINE     │
               ├──────────┬──────────┤
               ▼          ▼          ▼
         Carbon Model  Anomaly ML  Uncertainty Model
          (Pham 2019)  (IsoForest)  (Verra VM0007)
               └──────────┼──────────┘
                          ▼
          MRV FUSION ENGINE — Confidence Score
                          │
         ┌────────────────┴────────────────┐
         ▼                                 ▼
    Score ≥ 85%                       Score < 60%
         │                                 │
         ▼                                 ▼
LIVING CARBON CREDIT ENGINE    ORACLE → SMART CONTRACT
 (Mints conservative C_lower)   (Triggers Automatic FREEZE)
         │                                 │
         ▼                                 ▼
  ERC-1155 ACTIVE Token           Transfers Locked On-Chain!
```

### Microservices Architecture

| Service | Module | Port | Purpose |
|---|---|---|---|
| **Backend Hub & Portal** | M5 / M6 | `8000` | Orchestration, SQLite persistence, 4-Role UI |
| **AI / ML Intelligence** | M1 | `8001` | Carbon estimation, anomaly detection, uncertainty |
| **Digital Twin & GIS** | M2 | `8002` | Spatial boundary, satellite NDVI, temporal twin |
| **Blockchain Smart Contract** | M4 | Local/Amoy | ERC-1155 Living Credits, on-chain state machine |

---

## 4. Technical Innovation

### 4.1 — The Digital Carbon Twin

Every registered project gets a **living digital mirror** of the real ecosystem. This twin is not a static record — it is a time-versioned state that updates with every monitoring cycle:

| Snapshot | Carbon (tCO₂e) | Health Score | Confidence | Permanence |
|---|---|---|---|---|
| **Day 1 (Baseline)** | 32,100 | 88/100 | 91% | 93% |
| **After cyclone event** | 21,450 | 51/100 | 89% | 61% |
| **Post-restoration** | 28,800 | 79/100 | 92% | 84% |

The twin stores spatial boundary (GeoJSON polygon), Sentinel-2 NDVI composites, IoT telemetry streams, community field reports, and carbon state — all time-stamped and immutable.

### 4.2 — AI/ML Intelligence Engine (Three Outputs)

**A. Carbon Estimation** — Calibrated against 371 literature + NASA GEDI samples:
```
biomass = a + b·NDVI + c·NDVI²   (Pham et al. 2019 coefficients)
carbon  = biomass × carbon_fraction
CO₂e    = carbon × (44/12)
```
Validated against real Pichavaram Mangrove Reserve data (NDVI range 0.26–0.45).

**B. Two-Layer Anomaly Detection:**
- Layer 1: Rule-based thresholds (NDVI drop > 15%, salinity > 35 ppt, temperature > 38°C)
- Layer 2: IsolationForest trained on 500 normal IoT readings
- Output: `anomaly_score` (0.0 → 1.0), `severity`, `anomaly: true/false`

**C. Verra VM0007 Conservative Crediting:**
```
C_lower = C_estimate − 1.645σ     (90% one-sided conservative confidence interval)
```
*Example:* Estimate 42 tCO₂e, σ = 6 → **Mint only 32.1 tCO₂e**. Buyers are protected against over-crediting.

### 4.3 — Sensor Trust Score

IoT readings are cross-validated against satellite expectations:
- If a sensor reports salinity 32 ppt but the environment model expects 10–18 ppt → **sensor reliability warning** + trust score (e.g. 62/100)
- The MRV engine never blindly trusts a single IoT reading
- Current demo: Sensor Trust Score **96/100** for Pichavaram ground station

### 4.4 — MRV Confidence Fusion (5-Signal)

The MRV engine fuses five independent evidence streams into a single confidence score:

| Signal | Weight | Description |
|---|---|---|
| NDVI health | 30% | Satellite vegetation index |
| IoT sensor quality | 25% | Ground station telemetry |
| Anomaly severity | 20% | AI anomaly detection output |
| Historical consistency | 15% | 24-month NDVI trend (linear regression) |
| Community verification | 10% | Geotagged field reports |

- **Score ≥ 85%** → Mint eligible, credit stays ACTIVE
- **Score < 60%** → Automatic FREEZE triggered via oracle

### 4.5 — ERC-1155 Living Credit Smart Contract

Built on Solidity 0.8.24 + OpenZeppelin v5, deployed on Hardhat / Polygon Amoy testnet:

- **ERC-1155** standard: one token ID per plot per monitoring period (natural mapping to the Living Credit lifecycle)
- **On-chain state machine**: `PROPOSED → ACTIVE → FROZEN → REVERIFIED / REVOKED / RETIRED`
- **Transfer freeze enforcement**: Smart contract rejects transfers of FROZEN credits — no workaround possible
- **Retirement certificates**: Permanent on-chain proof of carbon offset for corporate buyers
- **IPFS evidence anchoring**: Raw data stays off-chain; only content-addressed hashes are anchored on-chain per monitoring cycle (tamper-evident, gas-efficient)

### 4.6 — Community as Active Verifiers

Local fisherfolk and coastal wardens are **first-line anomaly detectors**, not passive data sources:
- Submit geotagged field reports with photographic evidence
- Photos are hashed and pinned to IPFS (`ipfs://Qm...`), CID anchored on-chain
- Community reputation karma system rewards accurate, early reporting
- Community signal feeds directly into the MRV confidence score (10% weight)

---

## 5. Technology Stack

| Layer | Technology | Reason |
|---|---|---|
| **Backend API** | Python FastAPI | Async, auto-documented, production-ready |
| **AI/ML** | scikit-learn, NumPy, Pandas | IsolationForest anomaly + polynomial carbon regression |
| **Geospatial** | GeoPandas, Shapely, Folium | Spatial boundary, NDVI change detection, interactive maps |
| **Satellite EO** | Sentinel-2 (Google Earth Engine) | Free, publicly accessible, 10m resolution, 5-day revisit |
| **IoT Simulation** | Python simulator + bioclimatic range rules | Salinity, pH, Temperature, Soil Moisture streams |
| **Blockchain** | Solidity 0.8.24, Hardhat, OpenZeppelin v5 | ERC-1155 Living Credit state machine |
| **Web3** | ethers.js + JavaScript SDK | Frontend ↔ smart contract integration |
| **Evidence Storage** | IPFS (hash-anchored on-chain) | Off-chain data, on-chain integrity proof |
| **Frontend** | Vanilla HTML5 / CSS3 / JS (SPA) | Zero-framework, fast-loading, demo-stable |
| **Database** | SQLite | Lightweight, zero-config, demo-portable |
| **Testing** | Python `unittest` + Hardhat test suite | 136/136 automated checks passing |

---

## 6. Four-Role Portal System

TIDE provides dedicated dashboards for every stakeholder in the blue carbon lifecycle:

### 🏛️ Government / Registry Authority Portal
- System-wide acreage & credit KPIs (total plots, active credits, frozen events)
- MRV policy threshold sliders (`MINT_THRESHOLD`, `FREEZE_THRESHOLD`)
- Manual audit override controls
- Community report moderation queue

### 🌿 Project Developer / Field Officer Portal
- Plot registration (GPS polygon, area, ecosystem type, baseline NDVI)
- Real-time IoT Ground Station telemetry stream
- Sensor Trust Score display
- Continuous MRV estimation with confidence visualization
- Verra VM0007 C_lower minting interface

### 💼 ESG Corporate Buyer / Marketplace Portal
- Living Credits marketplace with full evidence trail per credit
- Proof-of-Permanence explorer (temporal state history)
- On-chain transfer protections (FROZEN credits visibly blocked)
- Permanent offset retirement with **Official Certificate of Carbon Retirement** (on-chain)

### 👥 Community Steward / Fisherfolk Portal
- Geotagged field reporting with photo upload
- IPFS CID generation and on-chain anchoring
- Community reputation karma score
- Public transparency feed (all community-submitted events)

---

## 7. Live Demo Script (6 Scenes, ~2 Minutes)

> This demo is driven by the top controller toolbar in the UI and can be triggered in real time for judges.

### Scene 1 — Healthy Baseline
- Plot `MNG-001` (Pichavaram, 280 Ha) registered with GPS polygon boundary
- Baseline NDVI: **0.42** | Status: **ACTIVE**
- Verra VM0007 creditable lower-bound: **32.1 tCO₂e** minted on-chain
- Digital Carbon Twin initialized with health score 88/100, permanence 93%

### Scene 2 — Real-Time IoT Ground Stream
- Ground station telemeters: Salinity **14 ppt**, pH **7.8**, Temp **28.5°C**
- Sensor Trust Score: **96/100** (cross-validated against satellite expectations)
- MRV confidence: **~90.5%** → credit remains ACTIVE

### Scene 3 — Community Field Alert
- Coastal warden submits: *"Mangrove clearing detected — north quadrant"*
- Geotagged photo pinned to IPFS: `ipfs://QmXyz...`
- CID anchored on-chain. Community signal feeds MRV engine.

### Scene 4 — Satellite Degradation Detected
- Sentinel-2 NDVI drops: **0.42 → 0.18** (−57% vegetation loss)
- AI anomaly severity spikes to **1.0**
- Fused MRV confidence drops to **~26%** — below FREEZE_THRESHOLD of 60%

### Scene 5 — Smart Contract Auto-Freeze ⚡ *(The Wow Moment)*
- Oracle calls `freezeCredit(plotId)` on-chain
- Living Credit status flips: **ACTIVE → FROZEN**
- Transaction hash displayed live on dashboard
- Attempt to transfer FROZEN credit → **rejected on-chain immediately**
- Reverification request created automatically

### Scene 6 — Reverification & Offset Retirement
- New field inspection clears anomaly → status restored: **REVERIFIED → ACTIVE**
- ESG corporate buyer retires **5.0 tCO₂e**
- **Official Certificate of Carbon Retirement** generated with on-chain proof
- Retired tokens permanently burned — no double-counting possible

---

## 8. Test Coverage & Reliability

| Module | Tests | Status |
|---|---|---|
| Backend Hub & Multi-Role Integration | 50 / 50 | ✅ 100% PASS |
| AI / ML Intelligence Engine | 31 / 31 | ✅ 100% PASS |
| Digital Twin & GIS | 55 / 55 | ✅ 100% PASS |
| Blockchain Smart Contract (Hardhat) | Full suite | ✅ 100% PASS |
| **Total** | **136 / 136** | ✅ **100% PASS** |

All 136 automated checks pass end-to-end across all four microservices.

---

## 9. Impact & Scalability

### Immediate Impact
- **Eliminates "zombie credits"** — credits that stay tradable after the ecosystem backing them degrades
- **Protects buyers** from unknowingly purchasing invalidated offsets
- **Empowers communities** as first-line ecosystem monitors with blockchain-verified contributions
- **Provides regulators** with a tamper-evident, real-time dashboard of all registered plots

### Alignment with National Programs
- TIDE is designed as a **possible future digital MRV layer for MISHTI**, India's ~540 km² mangrove restoration program
- Methodology inspired by **Verra VM0007 / VM0033** — the international gold standard for tidal wetland carbon accounting
- Aligns with India's **NDC commitments** on blue carbon and coastal ecosystem protection

### Scalability Path
- Add additional plot registrations (currently seeded with Pichavaram, Sundarbans, Gulf of Mannar)
- Integrate real Sentinel-2 API pipeline (Google Earth Engine connector is partially built)
- Connect real ESP32 IoT sensors (MQTT bridge is architecturally present)
- Deploy to Polygon Mainnet / Polygon zkEVM for production-grade transactions
- Open the Community Portal as a mobile-first PWA for fisherfolk with low-bandwidth devices

---

## 10. Team Structure & Ownership

| Member | Module | Owns | Day-3 Deliverable |
|---|---|---|---|
| **M1 — AI/ML Lead** | `ai/` | Carbon regression, IsolationForest anomaly, Verra uncertainty, NDVI trend | Working `/api/ai/*` service — all 31 tests passing |
| **M2 — Digital Twin & GIS Lead** | `digital-twin/` | GeoJSON boundary, Sentinel-2 NDVI change detection, temporal twin | Functional map + twin dashboard with temporal state transitions |
| **M3 — IoT / Edge Lead** | `ai/simulator.py` | ESP32 sensor streams, MQTT bridge, bioclimatic rules, Sensor Trust Score | End-to-end sensor → backend data bridge |
| **M4 — Blockchain Lead** | `blockchain/` | ERC-1155 Living Credit, state machine, freeze/reverify, retirement | Deployed contract on Hardhat + visible on-chain state transitions |
| **M5 — Backend / MRV Lead** | `backend/` | FastAPI orchestration hub, SQLite, MRV confidence fusion, oracle bridge | Integration backbone — all modules connected |
| **M6 — Frontend & Community Lead** | `backend/templates/` | 4-Role Unified Portal SPA, Proof-of-Permanence explorer, 6-scene demo runner | All four dashboards live-wired to backend |

### What Each Member Says to Judges
- **M1:** *"Our AI doesn't only estimate carbon — it detects inconsistencies between reported, observed, and predicted ecosystem states, then quantifies uncertainty with a Verra-aligned conservative lower bound."*
- **M2:** *"Every project has a living Digital Carbon Twin that maintains its spatial and temporal carbon state — you can scrub through its entire history."*
- **M3:** *"Our IoT layer provides ground truth from the physical ecosystem and assigns each sensor a Trust Score — the MRV engine never blindly trusts a single reading."*
- **M4:** *"Our carbon credits are living assets on-chain — they move between active, frozen, reverified, and revoked states automatically based on real-world evidence."*
- **M5:** *"Our MRV engine fuses five independent evidence streams — satellite, IoT, community, historical trend, and anomaly — into a single, auditable confidence score."*
- **M6:** *"Local communities become active verification participants. Their geotagged field reports are cryptographically anchored to IPFS and feed directly into the credit validity decision."*

---

## 11. Anticipated Judge Questions & Answers

**Q: "Why blockchain instead of a normal database?"**  
A: A shared database requires trusting one party to run it honestly. Blockchain provides shared auditability, credit ownership, and status transitions that are verifiable by every independent stakeholder — project developer, government, buyer, and community — without requiring any single party to be trusted as the record-keeper.

**Q: "Can blockchain actually prove the carbon is real?"**  
A: No — and we say this proactively. Blockchain records *submitted evidence* and *state transitions*. Independent field validation, model calibration, and governance are still required. What we prove is that the monitoring record was not silently altered after the fact.

**Q: "Why is the credit 'living'?"**  
A: Because the ecosystem backing it is living. A static certificate issued once is only as good as the audit that issued it. A Living Credit is only as good as the ecosystem right now — new satellite, IoT, or community evidence can freeze, reduce, reverify, or revoke it at any time.

**Q: "What happens to a credit that has already been sold and then gets frozen?"**  
A: The prototype blocks further transfer and logs a freeze/reversal event on-chain. In a production system this would require retired-credit compensation rules, buffer pools, and buyer notification — we flag this as a known future work item, not a gap we didn't consider.

**Q: "How do you handle false satellite alarms?"**  
A: We require three independent confirmations before acting: NDVI change must persist over multiple observations, IoT sensor readings must corroborate the satellite signal, and community/field reports are used as a third check. No single data stream can freeze a credit alone.

**Q: "Why NDVI? Isn't it a crude signal?"**  
A: NDVI is an accessible, freely available, and demonstrably correlated vegetation proxy appropriate for a prototype. We clearly label our estimates as not certified. A production system would additionally require field biomass sampling, sediment carbon cores, and accredited auditor sign-off.

**Q: "What real data are you using?"**  
A: Our carbon model is calibrated on 371 data points combining real NASA GEDI LiDAR samples and literature values for mangroves (Pham et al. 2019). Our NDVI time series is 39 real observations from Google Earth Engine (August 2024 – June 2026) for Pichavaram, Tamil Nadu.

---

## 12. Methodology Disclaimer (State This Proactively)

> *"TIDE is a proof-of-concept prototype inspired by established blue-carbon accounting principles (Verra VM0007/VM0033, VCS AFOLU Non-Permanence Risk Tool). It is not itself a certified methodology or an approved carbon-credit registry. All carbon estimates and credit quantities in the demo are for demonstration purposes only."*

---

## 13. One-Slide Summary (for judges who just want the headline)

| | |
|---|---|
| **What** | Living Blue Carbon MRV Registry — carbon credits that freeze automatically when the ecosystem degrades |
| **How** | Fusing Sentinel-2 satellite, IoT ground sensors, and community field reports through AI into an ERC-1155 smart contract |
| **Why now** | MISHTI targets 540 km² of restoration with no continuous digital MRV layer. TIDE fills that gap. |
| **Proof** | 136/136 automated tests passing across 4 microservices + full 6-scene live demo in <2 minutes |
| **Differentiation** | "Living Credits" that self-freeze on degradation — not a mint-once token |

---

*Built for Smart India Hackathon | Ministry of Earth Sciences (MoES) | TIDE Registry — Because trust in blue carbon requires continuous verification.*
