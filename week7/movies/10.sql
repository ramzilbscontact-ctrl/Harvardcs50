-- Selectionne les noms distincts des realisateurs de films ayant une note superieure ou egale a 9.0
-- Jointures entre people, directors, movies et ratings
SELECT DISTINCT name FROM people
JOIN directors ON people.id = directors.person_id
JOIN movies ON directors.movie_id = movies.id
JOIN ratings ON movies.id = ratings.movie_id
WHERE rating >= 9.0;
