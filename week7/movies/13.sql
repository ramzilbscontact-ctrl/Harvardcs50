-- Selectionne les noms de toutes les personnes ayant joue dans un film avec Kevin Bacon (ne en 1958)
-- Exclut Kevin Bacon lui-meme du resultat
-- Utilise des sous-requetes pour trouver d'abord les films de Kevin Bacon, puis les co-acteurs
SELECT DISTINCT name FROM people
JOIN stars ON people.id = stars.person_id
WHERE movie_id IN (
    SELECT movie_id FROM stars WHERE person_id = (
        SELECT id FROM people WHERE name = 'Kevin Bacon' AND birth = 1958
    )
)
AND name != 'Kevin Bacon';
