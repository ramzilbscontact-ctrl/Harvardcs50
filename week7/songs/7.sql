-- Calcule l'energie moyenne des chansons de l'artiste Drake
-- Utilise une sous-requete pour trouver l'identifiant de Drake
SELECT AVG(energy) FROM songs WHERE artist_id = (SELECT id FROM artists WHERE name = 'Drake');
