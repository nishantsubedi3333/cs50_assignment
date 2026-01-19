SELECT AVG(T2.rating) FROM movies AS T1 JOIN ratings AS T2 ON T1.id = T2.movie_id WHERE T1.year=2012;
