-- Selectionne les noms distincts des acteurs ayant joue dans un film sorti en 2004
-- Trie par annee de naissance, utilise des jointures entre people, stars et movies
SELECT DISTINCT name FROM people
JOIN stars ON people.id = stars.person_id
JOIN movies ON stars.movie_id = movies.id
WHERE year = 2004
ORDER BY birth;
