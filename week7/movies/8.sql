-- Selectionne les noms des acteurs qui ont joue dans le film "Toy Story"
-- Utilise des sous-requetes imbriquees pour joindre les tables people, stars et movies
SELECT name FROM people WHERE id IN
(SELECT person_id FROM stars WHERE movie_id IN
(SELECT id FROM movies WHERE title = 'Toy Story'));
