-- Selectionne les titres et notes des films de 2010, tries par note decroissante puis par titre alphabetique
SELECT title, rating FROM movies
JOIN ratings ON movies.id = ratings.movie_id
WHERE year = 2010
ORDER BY rating DESC, title;
