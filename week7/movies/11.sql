-- Selectionne les 5 films les mieux notes dans lesquels Chadwick Boseman a joue
-- Trie par note decroissante et limite a 5 resultats
SELECT title FROM movies
JOIN ratings ON movies.id = ratings.movie_id
JOIN stars ON movies.id = stars.movie_id
JOIN people ON stars.person_id = people.id
WHERE name = 'Chadwick Boseman'
ORDER BY rating DESC
LIMIT 5;
