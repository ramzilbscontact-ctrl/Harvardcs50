-- Selectionne les titres des films dans lesquels Bradley Cooper ET Jennifer Lawrence ont joue ensemble
-- Utilise INTERSECT pour trouver les films communs aux deux acteurs
SELECT title FROM movies
JOIN stars ON movies.id = stars.movie_id
JOIN people ON stars.person_id = people.id
WHERE name = 'Bradley Cooper'

INTERSECT

SELECT title FROM movies
JOIN stars ON movies.id = stars.movie_id
JOIN people ON stars.person_id = people.id
WHERE name = 'Jennifer Lawrence';
