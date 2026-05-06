-- Top Scoring Students Query
-- Retrieve the ID and NAME of the three highest-scoring students
-- Sorted by score in descending order, then by ID in ascending order for ties

SELECT ID, NAME
FROM STUDENT
ORDER BY SCORE DESC, ID ASC
LIMIT 3;
