SELECT title, rating FROM movies
JOIN ratings  ON movies.id = ratings.movie_id
WHERE year = 2010
AND id IN(
    SELECT movie_id FROM ratings
)
ORDER BY rating DESC, title ASC;
