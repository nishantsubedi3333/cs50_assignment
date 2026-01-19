SELECT DISTINCT T1.name FROM people AS T1 JOIN directors AS T2 ON T1.id = T2.person_id JOIN ratings AS T3 ON T2.movie_id = T3.movie_id WHERE T3.rating >= 9.0;
