

CREATE TABLE IF NOT EXISTS activity_themes (id INTEGER PRIMARY KEY, theme TEXT);

CREATE TABLE IF NOT EXISTS entities (id INTEGER PRIMARY KEY, denomination TEXT);

CREATE TABLE IF NOT EXISTS representatives (id INTEGER PRIMARY KEY, first_name TEXT, last_name TEXT, entity_fk INTEGER, FOREIGN KEY(entity_fk) REFERENCES entities(id));


