-- Compte le nombre de films de 2012 ayant une note de 10.0
SELECT COUNT(*) FROM movies WHERE year = 2012 AND id IN (SELECT movie_id FROM ratings WHERE rating = 10.0);
