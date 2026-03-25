-- Selectionne les noms des chansons de l'artiste Post Malone
-- Utilise une sous-requete pour trouver l'identifiant de l'artiste par son nom
SELECT name FROM songs WHERE artist_id = (SELECT id FROM artists WHERE name = 'Post Malone');
