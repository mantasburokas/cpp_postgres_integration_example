# QC Data App (C++ / PostgreSQL)

Console application to save and query JSON QC data in PostgreSQL. The table has an auto-increment `id` and a JSONB `data` column. Commands: **save** (store JSON with `qc_date_time` set to current UTC) and **query** (list all records).

## Prerequisites

- **Windows**: Docker Desktop, [vcpkg](https://vcpkg.io/en/docs/getting-started.html), and Visual Studio 2019/2022 with "Desktop development with C++" (or MSYS2/MinGW with `mingw-w64-x86_64-gcc` and CMake).
- **Linux**: Docker, CMake, g++, and system packages for libpqxx and nlohmann-json.
- **macOS**: Docker, CMake, and Homebrew packages for libpqxx and nlohmann-json.

## 1. Start PostgreSQL (Docker)

From the project root:

```powershell
docker-compose up -d
```

PostgreSQL listens on `localhost:5432`. Database, user, and password are set in [.env](.env) (defaults: `pdk` / `pdk` / `pdk`). The `qc_data` table is created automatically via [init.sql](init.sql).

To load `.env` in your shell before running the app (optional):

```powershell
Get-Content .env | ForEach-Object { if ($_ -match '^([^#][^=]+)=(.*)$') { [Environment]::SetEnvironmentVariable($matches[1].Trim(), $matches[2].Trim(), 'Process') } }
```

Or set the variables manually to match `.env` so the app can connect.

## 2. Build (Windows with vcpkg)

Install dependencies (once):

```powershell
vcpkg install libpqxx:x64-windows nlohmann-json:x64-windows
```

Configure and build (replace `C:\vcpkg` with your vcpkg path):

```powershell
cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=C:\vcpkg\scripts\buildsystems\vcpkg.cmake
cmake --build build --config Release
```

Run:

```powershell
.\build\Release\qc_app.exe
```

With Ninja:

```powershell
cmake -B build -S . -G Ninja -DCMAKE_TOOLCHAIN_FILE=C:\vcpkg\scripts\buildsystems\vcpkg.cmake
cmake --build build
.\build\qc_app.exe
```

## 3. Build (Linux)

```bash
sudo apt-get install -y libpqxx-dev nlohmann-json3-dev cmake g++
cmake -B build -S .
cmake --build build
./build/qc_app
```

## 4. Build (macOS)

```bash
brew install libpqxx nlohmann-json cmake
cmake -B build -S .
cmake --build build
./build/qc_app
```

## Usage

When you run the app, it connects using `POSTGRES_*` environment variables (or the defaults in code: `localhost`, `5432`, `pdk`, `pdk`, `pdk`).

- **save** – Prompts for JSON. Paste your JSON (multi-line OK), then press Enter. The app sets `qc_date_time` to current UTC and inserts the JSON into `qc_data`.
- **query** – Prints all rows (id and JSON data) from `qc_data`.
- **quit** (or **exit**) – Exits.

### Example: save

```
> save
Paste JSON (then press Enter on an empty line to finish):
{"qc_rig_person": "Gintaras", "servo_qc_person": "Austeja", "guidance_assembler": "Edgaras", "guidance_id": "AACF03", "pcb_batch_date": "2026-01-02", "pcb_version": "v6.3", "chip_id": "e662702427887234", "voltage": 4.06692, "imu_status": 11, "radio_status": 11, "mag_sensor": 189, "gyro_calib_status": 1, "ahrs_init_status": 11, "fin_1": 1492, "fin_2": 1503, "fin_3": 1515, "fin_4": 1502, "eeprom_status": 1}

Saved successfully.
```

### Example: query

```
> query
--- id: 1 ---
{"qc_date_time":"2026-02-10T14:30:00","qc_rig_person":"Gintaras",...}
Total: 1 record(s).
```

### Sample JSON (with optional qc_date_time; it will be overwritten on save)

```json
{
    "qc_date_time": "2026-01-23T16:15:24",
    "qc_rig_person": "Gintaras",
    "servo_qc_person": "Austeja",
    "guidance_assembler": "Edgaras",
    "guidance_id": "AACF03",
    "pcb_batch_date": "2026-01-02",
    "pcb_version": "v6.3",
    "chip_id": "e662702427887234",
    "voltage": 4.06692,
    "imu_status": 11,
    "radio_status": 11,
    "mag_sensor": 189,
    "gyro_calib_status": 1,
    "ahrs_init_status": 11,
    "fin_1": 1492,
    "fin_2": 1503,
    "fin_3": 1515,
    "fin_4": 1502,
    "eeprom_status": 1
}
```

## Project layout

- `docker-compose.yml` – PostgreSQL 15 service and volume.
- `init.sql` – Creates `qc_data` (id, data JSONB, created_at).
- `CMakeLists.txt` – Builds `qc_app` with libpqxx and nlohmann/json.
- `src/main.cpp` – Connection, save (JSON + UTC), query, and console loop.
- `.env` – Database connection parameters (used by Docker and, if loaded, by the app via environment variables).
