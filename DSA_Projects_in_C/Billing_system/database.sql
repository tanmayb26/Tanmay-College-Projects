CREATE DATABASE billing_system;

USE billing_system;

CREATE TABLE IF NOT EXISTS items
(
    item_id INT PRIMARY KEY AUTO_INCREMENT,
    item_name VARCHAR(100) NOT NULL,
    price DECIMAL(10,2) NOT NULL,
    stock INT NOT NULL
);

-- 2. CUSTOMERS TABLE

CREATE TABLE IF NOT EXISTS customers
(
    customer_id INT PRIMARY KEY AUTO_INCREMENT,
    customer_name VARCHAR(100) NOT NULL,
    mobile VARCHAR(15)
);

-- 3. BILLS TABLE

CREATE TABLE IF NOT EXISTS bills
(
    bill_id INT PRIMARY KEY AUTO_INCREMENT,
    bill_date DATE,
    customer_id INT,
    subtotal DECIMAL(10,2),
    gst_amount DECIMAL(10,2),
    total DECIMAL(10,2),

    FOREIGN KEY (customer_id)
    REFERENCES customers(customer_id)
);

-- 4. BILL DETAILS TABLE

CREATE TABLE IF NOT EXISTS bill_details
(
    detail_id INT PRIMARY KEY AUTO_INCREMENT,
    bill_id INT,
    item_id INT,
    quantity INT,
    price DECIMAL(10,2),
    amount DECIMAL(10,2),

    FOREIGN KEY (bill_id)
    REFERENCES bills(bill_id),

    FOREIGN KEY (item_id)
    REFERENCES items(item_id)
);

-- 5. INSERT SAMPLE ITEMS

INSERT INTO items (item_name, price, stock)
VALUES
('Pen', 10.00, 100),
('Book', 50.00, 50),
('Pencil', 5.00, 200),
('Notebook', 40.00, 75),
('Eraser', 5.00, 100);

-- 6. DISPLAY ALL TABLES

SHOW TABLES;

-- 7. DISPLAY ITEMS

SELECT * FROM items;

-- 8. DISPLAY CUSTOMERS

SELECT * FROM customers;

-- 9. DISPLAY BILLS

SELECT * FROM bills;

-- 10. DISPLAY BILL DETAILS

SELECT * FROM bill_details;

