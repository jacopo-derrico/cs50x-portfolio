SELECT title,rating FROM movies AS movie JOIN ratings AS vote ON movie.id = vote.movie_id WHERE movie.year = 2010 ORDER BY vote.rating DESC , movie.title;
