-- Calcule la note moyenne de tous les films sortis en 2012
SELECT AVG(rating) FROM ratings WHERE movie_id IN (SELECT id FROM movies WHERE year = 2012);
