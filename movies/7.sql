SELECT T1.title, T2.rating FROM movies AS T1 JOIN ratings AS T2 ON T1.id = T2.movie_id WHERE T1.year = 2010 ORDER BY T2.rating DESC, T1.title ASC;
