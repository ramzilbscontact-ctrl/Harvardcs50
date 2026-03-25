-- Selectionne les 5 chansons les plus longues (par duree en millisecondes, ordre decroissant)
SELECT name FROM songs ORDER BY duration_ms DESC LIMIT 5;
