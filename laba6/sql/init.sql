DROP TABLE IF EXISTS tournament_sponsors CASCADE;
DROP TABLE IF EXISTS matches CASCADE;
DROP TABLE IF EXISTS players CASCADE;
DROP TABLE IF EXISTS tournaments CASCADE;
DROP TABLE IF EXISTS sponsors CASCADE;
DROP TABLE IF EXISTS teams CASCADE;

CREATE TABLE teams (
    team_id SERIAL PRIMARY KEY,
    team_name VARCHAR(100) NOT NULL UNIQUE,
    region VARCHAR(50) NOT NULL,
    founded_year INT NOT NULL CHECK (founded_year >= 1995),
    rating INT NOT NULL DEFAULT 1000 CHECK (rating >= 0)
);

CREATE TABLE players (
    player_id SERIAL PRIMARY KEY,
    nickname VARCHAR(50) NOT NULL UNIQUE,
    full_name VARCHAR(120) NOT NULL,
    role VARCHAR(40) NOT NULL,
    age INT NOT NULL CHECK (age BETWEEN 14 AND 50),
    team_id INT REFERENCES teams(team_id) ON DELETE SET NULL
);

CREATE TABLE tournaments (
    tournament_id SERIAL PRIMARY KEY,
    title VARCHAR(120) NOT NULL,
    game VARCHAR(80) NOT NULL,
    start_date DATE NOT NULL,
    prize_pool NUMERIC(12, 2) NOT NULL CHECK (prize_pool >= 0),
    venue VARCHAR(120) NOT NULL
);

CREATE TABLE matches (
    match_id SERIAL PRIMARY KEY,
    tournament_id INT NOT NULL REFERENCES tournaments(tournament_id) ON DELETE CASCADE,
    team1_id INT NOT NULL REFERENCES teams(team_id) ON DELETE CASCADE,
    team2_id INT NOT NULL REFERENCES teams(team_id) ON DELETE CASCADE,
    match_date TIMESTAMP NOT NULL,
    score1 INT NOT NULL DEFAULT 0 CHECK (score1 >= 0),
    score2 INT NOT NULL DEFAULT 0 CHECK (score2 >= 0),
    status VARCHAR(20) NOT NULL DEFAULT 'Scheduled'
        CHECK (status IN ('Scheduled', 'Finished', 'Canceled')),
    CHECK (team1_id <> team2_id)
);

CREATE TABLE sponsors (
    sponsor_id SERIAL PRIMARY KEY,
    company_name VARCHAR(100) NOT NULL UNIQUE,
    sphere VARCHAR(60) NOT NULL,
    contract_amount NUMERIC(12, 2) NOT NULL CHECK (contract_amount > 0)
);

CREATE TABLE tournament_sponsors (
    tournament_id INT NOT NULL REFERENCES tournaments(tournament_id) ON DELETE CASCADE,
    sponsor_id INT NOT NULL REFERENCES sponsors(sponsor_id) ON DELETE CASCADE,
    PRIMARY KEY (tournament_id, sponsor_id)
);

-- Наполнение данными
INSERT INTO teams (team_name, region, founded_year, rating) VALUES
('CyberWolves', 'Сибирь', 2018, 1750),
('NovaFive', 'Москва', 2020, 1920),
('AltaiGamers', 'Сибирь', 2019, 1600),
('RedFox', 'Урал', 2016, 1810),
('ZeroLag', 'Санкт-Петербург', 2021, 1450);

INSERT INTO players (nickname, full_name, role, age, team_id) VALUES
('Wolf1k', 'Иванов Алексей', 'IGL', 22, 1),
('Frost', 'Петров Дмитрий', 'AWPer', 20, 1),
('NovaX', 'Сидоров Кирилл', 'Entry', 19, 2),
('Mirage', 'Кузнецова Анна', 'Support', 21, 2),
('Altai_Boy', 'Смирнов Егор', 'Rifler', 23, 3),
('FoxFire', 'Волков Никита', 'IGL', 25, 4),
('Sniper99', 'Морозов Илья', 'AWPer', 18, 4),
('Ghost', 'Новиков Артём', 'Rifler', 24, NULL);

INSERT INTO tournaments (title, game, start_date, prize_pool, venue) VALUES
('Siberia Major 2026', 'Counter-Strike 2', '2026-03-10', 500000.00, 'Новосибирск-Экспо'),
('Dota Arena Cup', 'Dota 2', '2026-04-05', 250000.00, 'ArenaX Hall 1'),
('Valorant Ural Clash', 'Valorant', '2026-05-12', 150000.00, 'Екатеринбург Арена'),
('CS2 Autumn Open', 'Counter-Strike 2', '2026-09-01', 80000.00, 'ArenaX Hall 2');

INSERT INTO matches (tournament_id, team1_id, team2_id, match_date, score1, score2, status) VALUES
(1, 1, 2, '2026-03-11 14:00:00', 2, 1, 'Finished'),
(1, 4, 3, '2026-03-11 17:00:00', 2, 0, 'Finished'),
(1, 1, 4, '2026-03-12 16:00:00', 1, 2, 'Finished'),
(2, 2, 3, '2026-04-06 12:00:00', 2, 1, 'Finished'),
(2, 5, 1, '2026-04-06 15:00:00', 0, 2, 'Finished'),
(3, 4, 2, '2026-05-13 18:00:00', 0, 0, 'Scheduled'),
(4, 3, 5, '2026-09-02 13:00:00', 0, 0, 'Scheduled');

INSERT INTO sponsors (company_name, sphere, contract_amount) VALUES
('TechByte', 'Электроника', 120000.00),
('EnergyDrink', 'Напитки', 85000.00),
('CloudNet', 'IT-инфраструктура', 200000.00),
('GamePeripherals', 'Периферия', 60000.00);

INSERT INTO tournament_sponsors (tournament_id, sponsor_id) VALUES
(1, 1), (1, 3), (2, 2), (2, 3), (3, 1), (4, 4);