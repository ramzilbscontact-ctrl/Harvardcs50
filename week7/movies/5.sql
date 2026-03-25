-- Selectionne les titres et annees des films Harry Potter, tries par annee de sortie
SELECT title, year FROM movies WHERE title LIKE 'Harry Potter%' ORDER BY year;
