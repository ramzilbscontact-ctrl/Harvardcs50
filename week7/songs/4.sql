-- Selectionne les chansons ayant une danceabilite, une energie et une valence superieures a 0.75
-- (chansons joyeuses, energiques et dansantes)
SELECT name FROM songs WHERE danceability > 0.75 AND energy > 0.75 AND valence > 0.75;
