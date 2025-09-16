CREATE TABLE wormholes (
id INTEGER PRIMARY KEY AUTOINCREMENT,
map_from TEXT NOT NULL,
map_to TEXT NOT NULL,
x REAL,
y REAL,
theta REAL,
radius REAL
);


INSERT INTO wormholes(map_from, map_to, x, y, theta, radius) VALUES ('room1','room2', 1.2, -0.5, 0.0, 0.6);