SELECT T3.name FROM movies AS T1 JOIN stars AS T2  ON T1.id=T2.movie_id JOIN people AS T3 ON T2.person_id=T3.id WHERE T1.title='Toy Story';
