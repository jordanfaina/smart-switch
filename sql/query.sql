-- Select database
USE edge_device;

-- Query to retrieve all data logs ordered by entry_id in descending order
SELECT *
FROM data_logs
ORDER BY entry_id DESC;