-- QC data table: auto-increment id + JSONB column
CREATE TABLE IF NOT EXISTS qc_data (
    id SERIAL PRIMARY KEY,
    data JSONB NOT NULL,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);
