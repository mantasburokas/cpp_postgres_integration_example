#include <chrono>
#include <ctime>
#include <iostream>
#include <sstream>
#include <string>

#include <nlohmann/json.hpp>
#include <pqxx/pqxx>

namespace {

std::string get_connection_string() {
    const char* host = std::getenv("POSTGRES_HOST");
    const char* port = std::getenv("POSTGRES_PORT");
    const char* db = std::getenv("POSTGRES_DB");
    const char* user = std::getenv("POSTGRES_USER");
    const char* password = std::getenv("POSTGRES_PASSWORD");
    if (!host) host = "localhost";
    if (!port) port = "5432";
    if (!db) db = "pdk";
    if (!user) user = "pdk";
    if (!password) password = "pdk";

    std::ostringstream oss;
    oss << "host=" << host << " port=" << port << " dbname=" << db
        << " user=" << user << " password=" << password;
    return oss.str();
}

// Returns current UTC time as "YYYY-MM-DDTHH:MM:SS"
std::string utc_now_iso() {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm* tm = std::gmtime(&t);
    if (!tm) return "1970-01-01T00:00:00";
    char buf[32];
    if (std::strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%S", tm) == 0)
        return "1970-01-01T00:00:00";
    return std::string(buf);
}

void save(pqxx::connection& conn, const std::string& json_str) {
    pqxx::work tx(conn);
    tx.exec("INSERT INTO qc_data (data) VALUES ($1::jsonb)", pqxx::params{json_str});
    tx.commit();
    std::cout << "Saved successfully.\n";
}

void query(pqxx::connection& conn) {
    pqxx::read_transaction tx(conn);
    pqxx::result r = tx.exec("SELECT id, data FROM qc_data ORDER BY id");
    if (r.empty()) {
        std::cout << "No records found.\n";
        return;
    }
    for (auto row : r) {
        std::cout << "--- id: " << row[0].as<int>() << " ---\n";
        std::cout << row[1].as<std::string>() << "\n";
    }
    std::cout << "Total: " << r.size() << " record(s).\n";
}

nlohmann::json default_qc_json() {
    return {
        {"qc_date_time", "2026-01-23T16:15:24"},
        {"qc_rig_person", "Gintaras"},
        {"servo_qc_person", "Austeja"},
        {"guidance_assembler", "Edgaras"},
        {"guidance_id", "AACF03"},
        {"pcb_batch_date", "2026-01-02"},
        {"pcb_version", "v6.3"},
        {"chip_id", "e662702427887234"},
        {"voltage", 4.06692},
        {"imu_status", 11},
        {"radio_status", 11},
        {"mag_sensor", 189},
        {"gyro_calib_status", 1},
        {"ahrs_init_status", 11},
        {"fin_1", 1492},
        {"fin_2", 1503},
        {"fin_3", 1515},
        {"fin_4", 1502},
        {"eeprom_status", 1}
    };
}

}  // namespace

int main() {
    std::string conn_str = get_connection_string();
    try {
        pqxx::connection conn(conn_str);
        if (!conn.is_open()) {
            std::cerr << "Failed to connect to PostgreSQL.\n";
            return 1;
        }
        std::cout << "Connected. Commands: save | query | quit\n";

        std::string cmd;
        while (std::cout << "> ", std::getline(std::cin, cmd)) {
            if (cmd.empty()) continue;

            if (cmd == "quit" || cmd == "exit") break;

            if (cmd == "save") {
                try {
                    auto j = default_qc_json();
                    j["qc_date_time"] = utc_now_iso();
                    save(conn, j.dump());
                } catch (const std::exception& e) {
                    std::cerr << "Error: " << e.what() << "\n";
                }
                continue;
            }

            if (cmd == "query") {
                try {
                    query(conn);
                } catch (const std::exception& e) {
                    std::cerr << "Error: " << e.what() << "\n";
                }
                continue;
            }

            std::cerr << "Unknown command. Use: save | query | quit\n";
        }
    } catch (const pqxx::sql_error& e) {
        std::cerr << "SQL error: " << e.what() << "\n";
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
