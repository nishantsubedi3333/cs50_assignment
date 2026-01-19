SELECT DISTINCT T1.name FROM people AS T1 JOIN stars AS T2 ON T1.id = T2.person_id JOIN movies AS T3 ON T2.movie_id = T3.id WHERE T3.year = 2004 ORDER BY T1.birth;
