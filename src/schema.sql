CREATE TABLE shoppingCart (
    id PRIMARY KEY,
    created_at TIMESTAMP

);

CREATE TABLE Item(
    id PRIMARY KEY,
    name VARCHAR(255),
    target_quantity INT
);

