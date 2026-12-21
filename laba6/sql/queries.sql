-- 1. INNER JOIN: игроки и названия их команд
SELECT p.nickname, p.role, t.team_name, t.rating
FROM players p
INNER JOIN teams t ON p.team_id = t.team_id
ORDER BY t.rating DESC, p.nickname;

-- 2. LEFT JOIN + COUNT: все команды и число проведённых матчей 
SELECT t.team_name,
       COUNT(m.match_id) AS total_matches
FROM teams t
LEFT JOIN matches m
       ON t.team_id = m.team1_id OR t.team_id = m.team2_id
GROUP BY t.team_id, t.team_name
ORDER BY total_matches DESC, t.team_name;

-- 3. WHERE + ORDER BY: турниры с призовым фондом больше 200000
SELECT title, game, start_date, prize_pool
FROM tournaments
WHERE prize_pool > 200000
ORDER BY prize_pool DESC;

-- 4. GROUP BY + HAVING + агрегатные функции: регионы с >1 командой
SELECT region,
       COUNT(*) AS teams_count,
       ROUND(AVG(rating), 1) AS avg_rating,
       MAX(rating) AS max_rating
FROM teams
GROUP BY region
HAVING COUNT(*) > 1
ORDER BY avg_rating DESC;

-- 5. Множественный JOIN + WHERE: завершённые матчи, где победила команда 1
SELECT tr.title AS tournament,
       t1.team_name AS team1,
       m.score1,
       t2.team_name AS team2,
       m.score2,
       m.match_date
FROM matches m
JOIN tournaments tr ON m.tournament_id = tr.tournament_id
JOIN teams t1 ON m.team1_id = t1.team_id
JOIN teams t2 ON m.team2_id = t2.team_id
WHERE m.status = 'Finished' AND m.score1 > m.score2
ORDER BY m.match_date;

-- 6. Агрегатные функции SUM, AVG, MIN, MAX, COUNT: статистика по турнирам
SELECT COUNT(*) AS tournaments_count,
       SUM(prize_pool) AS total_prize_pool,
       ROUND(AVG(prize_pool), 2) AS avg_prize_pool,
       MIN(prize_pool) AS min_prize_pool,
       MAX(prize_pool) AS max_prize_pool
FROM tournaments;

-- 7. Подзапрос с IN: команды, участвовавшие в турнирах с фондом > 200000
SELECT team_name, region, rating
FROM teams
WHERE team_id IN (
    SELECT team1_id FROM matches
    WHERE tournament_id IN (
        SELECT tournament_id FROM tournaments WHERE prize_pool > 200000)
    UNION
    SELECT team2_id FROM matches
    WHERE tournament_id IN (
        SELECT tournament_id FROM tournaments WHERE prize_pool > 200000)
)
ORDER BY rating DESC;

-- 8. LEFT JOIN + IS NULL: команды, у которых нет игроков
SELECT t.team_name, t.region
FROM teams t
LEFT JOIN players p ON t.team_id = p.team_id
WHERE p.player_id IS NULL;

-- 9. CASE + GROUP BY + HAVING: число спонсоров и сумма контрактов по сферам
SELECT sphere,
       COUNT(DISTINCT s.sponsor_id) AS sponsors_cnt,
       SUM(s.contract_amount) AS total_contracts,
       CASE
           WHEN SUM(s.contract_amount) >= 150000 THEN 'Крупный бюджет'
           ELSE 'Средний бюджет'
       END AS budget_level
FROM sponsors s
JOIN tournament_sponsors ts ON ts.sponsor_id = s.sponsor_id
GROUP BY sphere
HAVING SUM(s.contract_amount) > 0
ORDER BY total_contracts DESC;

-- 10. Сложный запрос: сводка по турнирам (матчи + спонсоры + доля призового фонда)
SELECT tr.title,
       tr.game,
       tr.prize_pool,
       COUNT(DISTINCT m.match_id) AS matches_cnt,
       COUNT(DISTINCT ts.sponsor_id) AS sponsors_cnt,
       COALESCE(SUM(s.contract_amount), 0) AS sponsor_money,
       ROUND(100.0 * COALESCE(SUM(DISTINCT s.contract_amount), 0) / tr.prize_pool, 1) AS coverage_pct
FROM tournaments tr
LEFT JOIN matches m ON m.tournament_id = tr.tournament_id
LEFT JOIN tournament_sponsors ts ON ts.tournament_id = tr.tournament_id
LEFT JOIN sponsors s ON s.sponsor_id = ts.sponsor_id
GROUP BY tr.tournament_id, tr.title, tr.game, tr.prize_pool
ORDER BY tr.prize_pool DESC;