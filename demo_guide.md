# 🌊 TIDE Registry — Demo & Presentation Guide

## 🚀 Starting the Project

```powershell
# From the project root — one command launches everything
powershell -ExecutionPolicy Bypass -File .\start.ps1
```

Then open **[http://localhost:8000](http://localhost:8000)** in your browser.

---

## 🔑 User Login Credentials

All portals now have a login gate. The credentials are **pre-filled** in the hint box on each login screen — just enter the password and click **Sign In**.

| Role | Portal | Email | Password |
|------|--------|-------|----------|
| 🏛️ **Government Admin** | Registry Authority | `admin@tide.gov.in` | `TIDE@Admin2025` |
| 🌿 **Project Developer** | Field Officer | `ravi.kumar@pichavaram.in` | `Developer@2025` |
| 💼 **ESG Buyer** | Marketplace | `esg@greentech-india.com` | `Buyer@ESG2025` |
| 👥 **Community Reporter** | Fisherfolk Portal | `selvam@pichavaram-fisherfolk.org` | `Community@2025` |

> **Demo tip:** Each login modal auto-fills the email and shows a credential hint card. Just type the password and press Enter — or the credentials are visible to click/copy right there.

---

## 🎬 6-Scene Live Demonstration Script

Use the **"6-Scene Continuous MRV Story"** bar at the top of the page to trigger scenes in order. Each button fires a preset scenario end-to-end.

### Scene 1 — Healthy Baseline Plot
**Portal:** Project Developer → login as Ravi Kumar

**Say:** *"This is MNG-001 — the Pichavaram Mangrove Forest, 280 hectares in Tamil Nadu. Sentinel-2 satellite NDVI reads 0.42 — healthy canopy. Our AI engine runs Verra VM0007 estimation and calculates a conservative creditable lower-bound of 32.1 tCO₂e."*

**Click:** `1. Healthy Plot` → then `🌿 Run AI Estimation`

---

### Scene 2 — Live IoT Telemetry
**Portal:** Project Developer

**Say:** *"Simultaneously, our on-ground IoT station validates from soil level: salinity 14 ppt, pH 7.8, temperature 28.5°C, sensor trust score 96/100. Three independent data streams all agree — this carbon is real and permanent."*

**Click:** `2. IoT Stream`

---

### Scene 3 — Community Ground-Truth Alert
**Portal:** Community Reporter → login as M. Selvam

**Say:** *"Local fisherfolk are the third data stream. Field warden Selvam files a geotagged alert from the north sector. This gets IPFS-hashed and anchored on-chain as verifiable evidence."*

**Click:** `3. Community Alert`
- Fill the form (pre-populated by demo scene) and show the submission

---

### Scene 4 — Satellite Degradation Detected
**Portal:** Project Developer

**Say:** *"Now watch what happens when something goes wrong. A cyclone hits the north sector — NDVI drops from 0.42 to 0.18, a 57% decline. Our AI anomaly detector spikes severity to 1.0 and the MRV confidence score falls below the 60% freeze threshold."*

**Click:** `4. Satellite Loss` → watch the MRV output update in real-time

---

### Scene 5 — Smart Contract Auto-Freeze
**Portal:** Buyer Marketplace

**Say:** *"The moment the score crosses the threshold, the smart contract rule fires automatically — no human needed. Credit status flips to FROZEN. Notice the Transfer and Retire buttons are now greyed out. On-chain trading is blocked."*

**Click:** `5. Auto-Freeze` → show the red FROZEN badge on the credit card

---

### Scene 6 — Reverification & Offset Retirement
**Portal:** Admin → login as Dr. Ananya Krishnan

**Say:** *"A ground inspection confirms the mangrove is recovering. The Registry Admin overrides the freeze and updates the status to REVERIFIED. The buyer can now retire their corporate offset and receive a permanent blockchain-anchored certificate."*

**Click:** `6. Reverify & Offset`
- Switch to Buyer portal → click **🔥 Retire Offset** on the reverified batch
- Show the **Certificate of Carbon Retirement** modal

---

## 🧭 Per-Role Feature Walkthrough

### 🏛️ Admin Portal (Dr. Ananya Krishnan)
Login → `admin@tide.gov.in` / `TIDE@Admin2025`

| Feature | What to Show |
|---------|--------------|
| **KPI Dashboard** | Total plots, active credits (tonnes), frozen credits, retired offsets |
| **Microservices Health** | Live ONLINE/OFFLINE status for all 3 microservices |
| **MRV Thresholds** | Click "⚙️ Configure Policy" — adjust mint/freeze thresholds live |
| **Credits Registry** | Full audit table with Activate / Freeze / Reverify controls |
| **Community Moderation** | Verify or dismiss field reports |

**Talking point:** *"This is the regulatory layer — Government has full audit visibility and manual override capability at every step."*

---

### 🌿 Project Developer Portal (Ravi Kumar)
Login → `ravi.kumar@pichavaram.in` / `Developer@2025`

| Feature | What to Show |
|---------|--------------|
| **Plot Overview** | MNG-001 metadata, acreage, ecosystem type, baseline NDVI |
| **IoT Ground Station** | Live sensor readings (salinity, pH, temperature, water level) |
| **Digital Twin State** | Live health score, permanence score, carbon stock |
| **MRV Pipeline** | Slide the NDVI slider → Run AI Estimation → see creditable output |
| **Mint Credits** | Click "🌱 Mint Verified Living Credit Batch" |
| **Register New Plot** | Click "+ Register New Plot" to show plot onboarding flow |

**Talking point:** *"The developer gets a real-time carbon digital twin — fusing satellite, IoT and community inputs. Conservative lower-bound minting protects buyers from over-crediting."*

---

### 💼 ESG Buyer Portal (Priya Mehta)
Login → `esg@greentech-india.com` / `Buyer@ESG2025`

| Feature | What to Show |
|---------|--------------|
| **Credit Cards** | Browse available batches with status, MRV score, creditable tonnes |
| **Proof-of-Permanence** | Explain the 3-stream verification and the formula C_lower = C_est − 1.645σ |
| **Transfer Credits** | Click "🔄 Transfer" → show wallet address form |
| **Retire Offset** | Click "🔥 Retire Offset" → fill beneficiary → generate certificate |
| **Certificate** | Show the immutable blockchain retirement certificate |

**Talking point:** *"Unlike traditional RECs, every TIDE credit carries a full Proof-of-Permanence audit trail. The buyer knows exactly what satellite image, what sensor reading, and what community confirmation backs their purchase."*

---

### 👥 Community Reporter Portal (M. Selvam)
Login → `selvam@pichavaram-fisherfolk.org` / `Community@2025`

| Feature | What to Show |
|---------|--------------|
| **Field Report Form** | Submit an observation (pre-filled in Scene 3) |
| **Karma Score** | Show 1,450 Steward Reputation Points |
| **Public Feed** | Live stream of community-verified ground-truth reports |

**Talking point:** *"Local fisherfolk have economic incentive to be honest watchdogs. Their geotagged evidence is IPFS-hashed and weighted into the MRV confidence score — making fraud extremely difficult."*

---

## 🗣️ Key Talking Points for Evaluators

### Why TIDE is Different from Existing Carbon Markets
> Traditional carbon credits are **one-time verified at issuance**. TIDE credits are **continuously verified** — every 8 seconds, live sensor data re-confirms the ecological health. The credit lives or gets frozen based on real nature.

### The 3-Stream Fusion Innovation
```
Sentinel-2 Satellite  ──┐
IoT Ground Sensors    ──┼──► AI Fusion Engine ──► MRV Score ──► Smart Contract
Community Field Obs   ──┘
```

### Verra VM0007 Compliance
> The formula `C_lower = C_estimate − 1.645σ` ensures a **90% statistical confidence** conservative lower-bound. This is the industry-accepted Verra methodology applied automatically on every estimation.

### Smart Contract Automation
> When MRV score drops below 60% (configurable), the smart contract **automatically freezes trading** — no human approval needed. This removes the trust problem at the heart of voluntary carbon markets.

---

## ⚡ Quick Reference — All Services

| Service | URL | Swagger Docs |
|---------|-----|--------------|
| Frontend + Backend Hub | http://localhost:8000 | http://localhost:8000/docs |
| AI / ML Engine | http://localhost:8001 | http://localhost:8001/docs |
| Digital Twin & GIS | http://localhost:8002 | http://localhost:8002/docs |

---

## 🧪 Running Tests (Optional — for Technical Evaluators)

```bash
# Backend integration tests (50 checks)
cd backend && python test_api.py

# AI/ML unit tests (31 checks)
cd ai && python test_api.py

# Digital Twin tests
cd digital-twin && python test_api.py
```
