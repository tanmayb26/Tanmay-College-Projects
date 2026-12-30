#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <mysql.h>

#define DEFAULT_CONFIG_FILE "db.cfg"

typedef struct {
    char host[128];
    char user[64];
    char password[128];
    char database[64];
    unsigned int port;
} DBConfig;

MYSQL *conn = NULL;

/* Remove spaces at the beginning and end of a config value. */
static char *trimConfig(char *text) {
    char *end;
    while (*text && isspace((unsigned char)*text)) text++;
    end = text + strlen(text);
    while (end > text && isspace((unsigned char)end[-1])) *--end = '\0';
    return text;
}

/* Create a sample config only when db.cfg does not exist. */
static int createConfigTemplate(const char *path) {
    FILE *fp = fopen(path, "w");
    if (!fp) {
        printf("Cannot create %s. Check folder permissions.\n", path);
        return 0;
    }
    fprintf(fp, "# Keep this file private; do not share your database password.\n");
    fprintf(fp, "host=localhost\n");
    fprintf(fp, "user=root\n");
    fprintf(fp, "password=YOUR_MYSQL_PASSWORD\n");
    fprintf(fp, "database=inventory_db\n");
    fprintf(fp, "port=3306\n");
    fclose(fp);
    printf("%s was created. Add your MySQL password, then run again.\n", path);
    return 1;
}

/* Read host, user, password, database and port from db.cfg. */
static int loadDBConfig(DBConfig *cfg, const char *path) {
    FILE *fp;
    char line[512];

    snprintf(cfg->host, sizeof(cfg->host), "localhost");
    snprintf(cfg->user, sizeof(cfg->user), "root");
    cfg->password[0] = '\0';
    cfg->database[0] = '\0';
    cfg->port = 3306;

    fp = fopen(path, "r");
    if (!fp) {
        createConfigTemplate(path);
        return 0;
    }

    while (fgets(line, sizeof(line), fp)) {
        char *key = trimConfig(line);
        char *equals, *value;
        size_t len;

        if (*key == '\0' || *key == '#' || *key == ';') continue;
        equals = strchr(key, '=');
        if (!equals) continue;

        *equals = '\0';
        key = trimConfig(key);
        value = trimConfig(equals + 1);
        len = strlen(value);

        if (len >= 2 && ((value[0] == '"' && value[len-1] == '"') ||
                         (value[0] == '\'' && value[len-1] == '\''))) {
            value[len-1] = '\0';
            value++;
        }

        if (strcmp(key, "host") == 0)
            snprintf(cfg->host, sizeof(cfg->host), "%s", value);
        else if (strcmp(key, "user") == 0)
            snprintf(cfg->user, sizeof(cfg->user), "%s", value);
        else if (strcmp(key, "password") == 0)
            snprintf(cfg->password, sizeof(cfg->password), "%s", value);
        else if (strcmp(key, "database") == 0 || strcmp(key, "db_name") == 0)
            snprintf(cfg->database, sizeof(cfg->database), "%s", value);
        else if (strcmp(key, "port") == 0) {
            char *endptr;
            unsigned long port = strtoul(value, &endptr, 10);
            if (*value && *endptr == '\0' && port > 0 && port <= 65535)
                cfg->port = (unsigned int)port;
        }
    }
    fclose(fp);

    if (cfg->password[0] == '\0' || cfg->database[0] == '\0') {
        printf("db.cfg must contain a password and database name.\n");
        return 0;
    }
    return 1;
}

/* ---------- Common helper functions ---------- */

void pauseScreen(void) {
    printf("\nPress Enter to continue...");
    getchar();
}

void readText(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

int readInt(const char *prompt) {
    char line[100];
    int value;
    while (1) {
        readText(prompt, line, sizeof(line));
        if (sscanf(line, "%d", &value) == 1) return value;
        printf("Invalid input. Please enter a whole number.\n");
    }
}

double readDouble(const char *prompt) {
    char line[100];
    double value;
    while (1) {
        readText(prompt, line, sizeof(line));
        if (sscanf(line, "%lf", &value) == 1 && value >= 0) return value;
        printf("Invalid input. Please enter a non-negative number.\n");
    }
}

int executeSQL(const char *query) {
    if (mysql_query(conn, query)) {
        printf("\nDatabase error: %s\n", mysql_error(conn));
        return 0;
    }
    return 1;
}

void escapeText(const char *input, char *output, size_t outputSize) {
    unsigned long needed = mysql_real_escape_string(conn, output, input,
                                                     (unsigned long)strlen(input));
    if (needed >= outputSize) output[outputSize - 1] = '\0';
    else output[needed] = '\0';
}

void showQuery(const char *query) {
    MYSQL_RES *result;
    MYSQL_ROW row;
    if (!executeSQL(query)) return;

    result = mysql_store_result(conn);
    if (result == NULL) {
        if (mysql_field_count(conn) != 0)
            printf("Unable to read result: %s\n", mysql_error(conn));
        return;
    }

    unsigned int fields = mysql_num_fields(result);
    MYSQL_FIELD *field;
    unsigned int i;

    printf("\n");
    while ((field = mysql_fetch_field(result)) != NULL)
        printf("%-22s", field->name);
    printf("\n");
    for (i = 0; i < fields; i++) printf("----------------------");
    printf("\n");

    while ((row = mysql_fetch_row(result)) != NULL) {
        for (i = 0; i < fields; i++)
            printf("%-22s", row[i] ? row[i] : "NULL");
        printf("\n");
    }
    mysql_free_result(result);
}

int recordExists(const char *query) {
    MYSQL_RES *result;
    MYSQL_ROW row;
    int found = 0;
    if (!executeSQL(query)) return 0;
    result = mysql_store_result(conn);
    if (result) {
        row = mysql_fetch_row(result);
        found = (row != NULL);
        mysql_free_result(result);
    }
    return found;
}

/* ---------- Database creation and connection ---------- */

int createDatabaseAndTables(void) {
    const char *queries[] = {
        "CREATE TABLE IF NOT EXISTS suppliers ("
        "supplier_id INT AUTO_INCREMENT PRIMARY KEY,"
        "supplier_name VARCHAR(100) NOT NULL,"
        "contact_person VARCHAR(100), phone VARCHAR(20),"
        "email VARCHAR(100), address VARCHAR(255))",

        "CREATE TABLE IF NOT EXISTS products ("
        "product_id INT AUTO_INCREMENT PRIMARY KEY,"
        "product_name VARCHAR(100) NOT NULL,"
        "category VARCHAR(50),"
        "purchase_price DECIMAL(10,2) NOT NULL,"
        "selling_price DECIMAL(10,2) NOT NULL,"
        "quantity INT NOT NULL DEFAULT 0,"
        "reorder_level INT DEFAULT 10,"
        "supplier_id INT NULL,"
        "FOREIGN KEY (supplier_id) REFERENCES suppliers(supplier_id),"
        "CHECK (purchase_price >= 0), CHECK (selling_price >= 0),"
        "CHECK (quantity >= 0))",

        "CREATE TABLE IF NOT EXISTS purchases ("
        "purchase_id INT AUTO_INCREMENT PRIMARY KEY,"
        "supplier_id INT NOT NULL,"
        "purchase_date DATE NOT NULL,"
        "total_amount DECIMAL(12,2),"
        "FOREIGN KEY (supplier_id) REFERENCES suppliers(supplier_id))",

        "CREATE TABLE IF NOT EXISTS purchase_items ("
        "purchase_item_id INT AUTO_INCREMENT PRIMARY KEY,"
        "purchase_id INT NOT NULL, product_id INT NOT NULL,"
        "quantity INT NOT NULL, unit_price DECIMAL(10,2) NOT NULL,"
        "subtotal DECIMAL(12,2),"
        "FOREIGN KEY (purchase_id) REFERENCES purchases(purchase_id),"
        "FOREIGN KEY (product_id) REFERENCES products(product_id),"
        "CHECK (quantity > 0))",

        "CREATE TABLE IF NOT EXISTS sales ("
        "sale_id INT AUTO_INCREMENT PRIMARY KEY,"
        "sale_date DATE NOT NULL, total_amount DECIMAL(12,2))",

        "CREATE TABLE IF NOT EXISTS sale_items ("
        "sale_item_id INT AUTO_INCREMENT PRIMARY KEY,"
        "sale_id INT NOT NULL, product_id INT NOT NULL,"
        "quantity INT NOT NULL, unit_price DECIMAL(10,2),"
        "subtotal DECIMAL(12,2),"
        "FOREIGN KEY (sale_id) REFERENCES sales(sale_id),"
        "FOREIGN KEY (product_id) REFERENCES products(product_id),"
        "CHECK (quantity > 0))"
    };

    size_t count = sizeof(queries) / sizeof(queries[0]);
    size_t i;
    for (i = 0; i < count; i++) {
        if (!executeSQL(queries[i])) return 0;
    }
    return 1;
}

/* Create the database named in db.cfg (if missing) and select it. */
int createDatabase(const char *name) {
    char query[200];

    if (strchr(name, '`') != NULL) {
        printf("Invalid database name in db.cfg.\n");
        return 0;
    }
    snprintf(query, sizeof(query), "CREATE DATABASE IF NOT EXISTS `%s`", name);
    if (!executeSQL(query)) return 0;

    if (mysql_select_db(conn, name)) {
        printf("Database error: %s\n", mysql_error(conn));
        return 0;
    }
    return 1;
}

int connectDB(const DBConfig *cfg) {
    conn = mysql_init(NULL);
    if (conn == NULL) {
        printf("MySQL initialization failed.\n");
        return 0;
    }

    if (mysql_real_connect(conn, cfg->host, cfg->user, cfg->password,
                           NULL, cfg->port, NULL, 0) == NULL) {
        printf("Connection failed: %s\n", mysql_error(conn));
        mysql_close(conn);
        conn = NULL;
        return 0;
    }

    if (!createDatabase(cfg->database) || !createDatabaseAndTables()) {
        mysql_close(conn);
        conn = NULL;
        return 0;
    }

    printf("\nMySQL connected successfully using settings from db.cfg.\n");
    return 1;
}

void closeDB(void) {
    if (conn != NULL) {
        mysql_close(conn);
        conn = NULL;
    }
}

/* ---------- Module 1: Product Management ---------- */

void addProduct(void) {
    char name[100], category[50], ename[201], ecat[101], query[1200];
    int quantity, reorder, supplier;
    double purchase, selling;

    readText("Product name: ", name, sizeof(name));
    readText("Category: ", category, sizeof(category));
    purchase = readDouble("Purchase price: ");
    selling = readDouble("Selling price: ");
    quantity = readInt("Opening quantity: ");
    reorder = readInt("Reorder level: ");
    supplier = readInt("Supplier ID (0 if none): ");

    if (strlen(name) == 0 || quantity < 0 || reorder < 0) {
        printf("Product name is required; quantity and reorder level cannot be negative.\n");
        return;
    }
    if (supplier > 0) {
        char check[200];
        snprintf(check, sizeof(check),
                 "SELECT supplier_id FROM suppliers WHERE supplier_id=%d", supplier);
        if (!recordExists(check)) {
            printf("Supplier ID does not exist.\n");
            return;
        }
    }

    escapeText(name, ename, sizeof(ename));
    escapeText(category, ecat, sizeof(ecat));
    if (supplier == 0)
        snprintf(query, sizeof(query),
          "INSERT INTO products(product_name,category,purchase_price,selling_price,quantity,reorder_level,supplier_id)"
          " VALUES('%s','%s',%.2f,%.2f,%d,%d,NULL)",
          ename, ecat, purchase, selling, quantity, reorder);
    else
        snprintf(query, sizeof(query),
          "INSERT INTO products(product_name,category,purchase_price,selling_price,quantity,reorder_level,supplier_id)"
          " VALUES('%s','%s',%.2f,%.2f,%d,%d,%d)",
          ename, ecat, purchase, selling, quantity, reorder, supplier);

    if (executeSQL(query)) printf("Product added successfully. Product ID: %llu\n",
                                  (unsigned long long)mysql_insert_id(conn));
}

void viewProducts(void) {
    showQuery("SELECT product_id,product_name,category,purchase_price,selling_price,quantity,reorder_level,supplier_id FROM products ORDER BY product_id");
}

void searchProduct(void) {
    int choice, id;
    char name[100], ename[201], query[500];
    choice = readInt("Search by: 1. Product ID  2. Product Name : ");
    if (choice == 1) {
        id = readInt("Enter product ID: ");
        snprintf(query, sizeof(query),
                 "SELECT * FROM products WHERE product_id=%d", id);
    } else if (choice == 2) {
        readText("Enter product name: ", name, sizeof(name));
        escapeText(name, ename, sizeof(ename));
        snprintf(query, sizeof(query),
                 "SELECT * FROM products WHERE product_name LIKE '%%%s%%'", ename);
    } else {
        printf("Invalid choice.\n");
        return;
    }
    showQuery(query);
}

void updateProduct(void) {
    int id, choice;
    double price;
    char name[100], category[50], ename[201], ecat[101], query[800];

    id = readInt("Enter product ID to update: ");
    snprintf(query, sizeof(query), "SELECT product_id FROM products WHERE product_id=%d", id);
    if (!recordExists(query)) {
        printf("Product not found.\n");
        return;
    }

    printf("1. Update name\n2. Update category\n3. Update purchase price\n");
    printf("4. Update selling price\n5. Update reorder level\n");
    choice = readInt("Choice: ");

    switch (choice) {
        case 1:
            readText("New product name: ", name, sizeof(name));
            escapeText(name, ename, sizeof(ename));
            snprintf(query, sizeof(query),
                     "UPDATE products SET product_name='%s' WHERE product_id=%d", ename, id);
            break;
        case 2:
            readText("New category: ", category, sizeof(category));
            escapeText(category, ecat, sizeof(ecat));
            snprintf(query, sizeof(query),
                     "UPDATE products SET category='%s' WHERE product_id=%d", ecat, id);
            break;
        case 3:
            price = readDouble("New purchase price: ");
            snprintf(query, sizeof(query),
                     "UPDATE products SET purchase_price=%.2f WHERE product_id=%d", price, id);
            break;
        case 4:
            price = readDouble("New selling price: ");
            snprintf(query, sizeof(query),
                     "UPDATE products SET selling_price=%.2f WHERE product_id=%d", price, id);
            break;
        case 5: {
            int level = readInt("New reorder level: ");
            if (level < 0) { printf("Invalid reorder level.\n"); return; }
            snprintf(query, sizeof(query),
                     "UPDATE products SET reorder_level=%d WHERE product_id=%d", level, id);
            break;
        }
        default: printf("Invalid choice.\n"); return;
    }
    if (executeSQL(query)) printf("Product updated successfully.\n");
}

void deleteProduct(void) {
    int id;
    char query[300];
    id = readInt("Enter product ID to delete: ");

    snprintf(query, sizeof(query),
      "SELECT product_id FROM purchase_items WHERE product_id=%d UNION "
      "SELECT product_id FROM sale_items WHERE product_id=%d", id, id);
    if (recordExists(query)) {
        printf("Cannot delete: this product has purchase/sales history.\n");
        return;
    }
    snprintf(query, sizeof(query), "DELETE FROM products WHERE product_id=%d", id);
    if (executeSQL(query)) {
        if (mysql_affected_rows(conn) > 0) printf("Product deleted.\n");
        else printf("Product ID not found.\n");
    }
}

void productMenu(void) {
    int choice;
    do {
        printf("\n--- PRODUCT MANAGEMENT ---\n");
        printf("1. Add Product\n2. View All Products\n3. Search Product\n");
        printf("4. Update Product\n5. Delete Product\n6. Back\n");
        choice = readInt("Enter choice: ");
        switch (choice) {
            case 1: addProduct(); break;
            case 2: viewProducts(); break;
            case 3: searchProduct(); break;
            case 4: updateProduct(); break;
            case 5: deleteProduct(); break;
            case 6: break;
            default: printf("Invalid choice.\n");
        }
        if (choice != 6) pauseScreen();
    } while (choice != 6);
}

/* ---------- Module 2: Supplier Management ---------- */

void addSupplier(void) {
    char name[100], person[100], phone[20], email[100], address[255];
    char n[201], p[201], ph[41], em[201], ad[511], query[1200];

    readText("Supplier name: ", name, sizeof(name));
    readText("Contact person: ", person, sizeof(person));
    readText("Phone: ", phone, sizeof(phone));
    readText("Email: ", email, sizeof(email));
    readText("Address: ", address, sizeof(address));

    if (strlen(name) == 0) { printf("Supplier name is required.\n"); return; }
    escapeText(name, n, sizeof(n)); escapeText(person, p, sizeof(p));
    escapeText(phone, ph, sizeof(ph)); escapeText(email, em, sizeof(em));
    escapeText(address, ad, sizeof(ad));

    snprintf(query, sizeof(query),
      "INSERT INTO suppliers(supplier_name,contact_person,phone,email,address)"
      " VALUES('%s','%s','%s','%s','%s')", n, p, ph, em, ad);
    if (executeSQL(query))
        printf("Supplier added. Supplier ID: %llu\n",
               (unsigned long long)mysql_insert_id(conn));
}

void viewSuppliers(void) {
    showQuery("SELECT * FROM suppliers ORDER BY supplier_id");
}

void searchSupplier(void) {
    int id;
    char query[300];
    id = readInt("Enter supplier ID: ");
    snprintf(query, sizeof(query), "SELECT * FROM suppliers WHERE supplier_id=%d", id);
    showQuery(query);
}

void updateSupplier(void) {
    int id, choice;
    char value[255], escaped[511], query[800];
    id = readInt("Enter supplier ID: ");
    snprintf(query, sizeof(query), "SELECT supplier_id FROM suppliers WHERE supplier_id=%d", id);
    if (!recordExists(query)) { printf("Supplier not found.\n"); return; }

    printf("1. Name  2. Contact person  3. Phone  4. Email  5. Address\n");
    choice = readInt("Select field: ");
    readText("Enter new value: ", value, sizeof(value));
    escapeText(value, escaped, sizeof(escaped));

    switch (choice) {
        case 1: snprintf(query,sizeof(query),"UPDATE suppliers SET supplier_name='%s' WHERE supplier_id=%d",escaped,id); break;
        case 2: snprintf(query,sizeof(query),"UPDATE suppliers SET contact_person='%s' WHERE supplier_id=%d",escaped,id); break;
        case 3: snprintf(query,sizeof(query),"UPDATE suppliers SET phone='%s' WHERE supplier_id=%d",escaped,id); break;
        case 4: snprintf(query,sizeof(query),"UPDATE suppliers SET email='%s' WHERE supplier_id=%d",escaped,id); break;
        case 5: snprintf(query,sizeof(query),"UPDATE suppliers SET address='%s' WHERE supplier_id=%d",escaped,id); break;
        default: printf("Invalid choice.\n"); return;
    }
    if (executeSQL(query)) printf("Supplier updated.\n");
}

void deleteSupplier(void) {
    int id;
    char query[400];
    id = readInt("Enter supplier ID to delete: ");
    snprintf(query, sizeof(query), "SELECT supplier_id FROM products WHERE supplier_id=%d UNION SELECT supplier_id FROM purchases WHERE supplier_id=%d", id, id);
    if (recordExists(query)) {
        printf("Cannot delete supplier because products or purchase history refers to it.\n");
        return;
    }
    snprintf(query, sizeof(query), "DELETE FROM suppliers WHERE supplier_id=%d", id);
    if (executeSQL(query)) {
        if (mysql_affected_rows(conn)) printf("Supplier deleted.\n");
        else printf("Supplier not found.\n");
    }
}

void supplierMenu(void) {
    int choice;
    do {
        printf("\n--- SUPPLIER MANAGEMENT ---\n");
        printf("1. Add Supplier\n2. View Suppliers\n3. Search Supplier\n");
        printf("4. Update Supplier\n5. Delete Supplier\n6. Back\n");
        choice = readInt("Enter choice: ");
        switch (choice) {
            case 1: addSupplier(); break;
            case 2: viewSuppliers(); break;
            case 3: searchSupplier(); break;
            case 4: updateSupplier(); break;
            case 5: deleteSupplier(); break;
            case 6: break;
            default: printf("Invalid choice.\n");
        }
        if (choice != 6) pauseScreen();
    } while (choice != 6);
}

/* ---------- Module 3: Purchase Management ---------- */

void addPurchase(void) {
    int supplier, product, quantity;
    double price, subtotal;
    char query[1000];
    MYSQL_RES *result;
    MYSQL_ROW row;
    int oldStock;

    supplier = readInt("Supplier ID: ");
    product = readInt("Product ID: ");
    quantity = readInt("Purchase quantity: ");
    price = readDouble("Purchase unit price: ");

    if (quantity <= 0 || price < 0) { printf("Quantity must be greater than zero.\n"); return; }

    snprintf(query, sizeof(query), "SELECT supplier_id FROM suppliers WHERE supplier_id=%d", supplier);
    if (!recordExists(query)) { printf("Supplier not found.\n"); return; }

    snprintf(query, sizeof(query), "SELECT quantity FROM products WHERE product_id=%d", product);
    if (!executeSQL(query)) return;
    result = mysql_store_result(conn);
    if (!result || !(row = mysql_fetch_row(result))) {
        if (result) mysql_free_result(result);
        printf("Product not found.\n"); return;
    }
    oldStock = atoi(row[0]);
    mysql_free_result(result);
    subtotal = quantity * price;

    if (!executeSQL("START TRANSACTION")) return;

    snprintf(query, sizeof(query),
      "INSERT INTO purchases(supplier_id,purchase_date,total_amount) VALUES(%d,CURDATE(),%.2f)",
      supplier, subtotal);
    if (!executeSQL(query)) { executeSQL("ROLLBACK"); return; }
    {
        unsigned long long purchaseID = mysql_insert_id(conn);
        snprintf(query, sizeof(query),
          "INSERT INTO purchase_items(purchase_id,product_id,quantity,unit_price,subtotal)"
          " VALUES(%llu,%d,%d,%.2f,%.2f)", purchaseID, product, quantity, price, subtotal);
        if (!executeSQL(query)) { executeSQL("ROLLBACK"); return; }
        snprintf(query, sizeof(query),
          "UPDATE products SET quantity=quantity+%d,purchase_price=%.2f WHERE product_id=%d",
          quantity, price, product);
        if (!executeSQL(query)) { executeSQL("ROLLBACK"); return; }
        if (!executeSQL("COMMIT")) { executeSQL("ROLLBACK"); return; }
        printf("\nPurchase saved successfully!\nPurchase ID: %llu\n", purchaseID);
        printf("Previous stock: %d\nPurchased quantity: %d\nAvailable stock: %d\n",
               oldStock, quantity, oldStock + quantity);
        printf("Total amount: %.2f\n", subtotal);
    }
}

void viewPurchases(void) {
    showQuery("SELECT p.purchase_id,p.purchase_date,s.supplier_name,pi.product_id,pr.product_name,pi.quantity,pi.unit_price,pi.subtotal "
              "FROM purchases p JOIN suppliers s ON p.supplier_id=s.supplier_id "
              "JOIN purchase_items pi ON p.purchase_id=pi.purchase_id "
              "JOIN products pr ON pi.product_id=pr.product_id ORDER BY p.purchase_id");
}

void purchaseMenu(void) {
    int choice;
    do {
        printf("\n--- PURCHASE MANAGEMENT ---\n1. Record Purchase\n2. View Purchase History\n3. Back\n");
        choice = readInt("Enter choice: ");
        if (choice == 1) addPurchase();
        else if (choice == 2) viewPurchases();
        else if (choice != 3) printf("Invalid choice.\n");
        if (choice != 3) pauseScreen();
    } while (choice != 3);
}

/* ---------- Module 4: Sales Management ---------- */

void addSale(void) {
    int product, quantity, stock;
    double price, subtotal;
    char query[800];
    MYSQL_RES *result;
    MYSQL_ROW row;

    product = readInt("Product ID: ");
    quantity = readInt("Sales quantity: ");
    if (quantity <= 0) { printf("Quantity must be greater than zero.\n"); return; }

    snprintf(query, sizeof(query),
             "SELECT product_name,selling_price,quantity FROM products WHERE product_id=%d", product);
    if (!executeSQL(query)) return;
    result = mysql_store_result(conn);
    if (!result || !(row = mysql_fetch_row(result))) {
        if (result) mysql_free_result(result);
        printf("Product not found.\n"); return;
    }
    price = atof(row[1]);
    stock = atoi(row[2]);
    {
        char productName[100];
        snprintf(productName, sizeof(productName), "%s", row[0]);
        mysql_free_result(result);

        if (stock < quantity) {
            printf("Insufficient stock. Available stock: %d\n", stock);
            return;
        }
        subtotal = quantity * price;

        if (!executeSQL("START TRANSACTION")) return;
        snprintf(query, sizeof(query),
                 "INSERT INTO sales(sale_date,total_amount) VALUES(CURDATE(),%.2f)", subtotal);
        if (!executeSQL(query)) { executeSQL("ROLLBACK"); return; }

        {
            unsigned long long saleID = mysql_insert_id(conn);
            snprintf(query, sizeof(query),
              "INSERT INTO sale_items(sale_id,product_id,quantity,unit_price,subtotal)"
              " VALUES(%llu,%d,%d,%.2f,%.2f)", saleID, product, quantity, price, subtotal);
            if (!executeSQL(query)) { executeSQL("ROLLBACK"); return; }

            /* Conditional update prevents stock from becoming negative. */
            snprintf(query, sizeof(query),
              "UPDATE products SET quantity=quantity-%d WHERE product_id=%d AND quantity >= %d",
              quantity, product, quantity);
            if (!executeSQL(query) || mysql_affected_rows(conn) != 1) {
                executeSQL("ROLLBACK");
                printf("Sale cancelled: stock changed or is insufficient.\n");
                return;
            }
            if (!executeSQL("COMMIT")) { executeSQL("ROLLBACK"); return; }

            printf("\nSales saved successfully!\nSale ID: %llu\n", saleID);
            printf("Product: %s\nSelling price: %.2f\nQuantity: %d\n",
                   productName, price, quantity);
            printf("Total bill: %.2f\nPrevious stock: %d\nRemaining stock: %d\n",
                   subtotal, stock, stock - quantity);
        }
    }
}

void viewSales(void) {
    showQuery("SELECT s.sale_id,s.sale_date,si.product_id,p.product_name,si.quantity,si.unit_price,si.subtotal "
              "FROM sales s JOIN sale_items si ON s.sale_id=si.sale_id "
              "JOIN products p ON si.product_id=p.product_id ORDER BY s.sale_id");
}

void salesMenu(void) {
    int choice;
    do {
        printf("\n--- SALES MANAGEMENT ---\n1. Record Sale\n2. View Sales History\n3. Back\n");
        choice = readInt("Enter choice: ");
        if (choice == 1) addSale();
        else if (choice == 2) viewSales();
        else if (choice != 3) printf("Invalid choice.\n");
        if (choice != 3) pauseScreen();
    } while (choice != 3);
}

/* ---------- Module 5: Stock Management ---------- */

void viewStock(void) {
    showQuery("SELECT product_id,product_name,category,quantity,reorder_level,purchase_price "
              "FROM products ORDER BY product_name");
}

void lowStockReport(void) {
    showQuery("SELECT product_id,product_name,quantity,reorder_level FROM products "
              "WHERE quantity > 0 AND quantity <= reorder_level ORDER BY quantity");
}

void outOfStockReport(void) {
    showQuery("SELECT product_id,product_name,category,quantity FROM products WHERE quantity=0");
}

void inventoryValue(void) {
    showQuery("SELECT SUM(quantity * purchase_price) AS total_inventory_value FROM products");
}

void stockMenu(void) {
    int choice;
    do {
        printf("\n--- STOCK MANAGEMENT ---\n");
        printf("1. Current Stock\n2. Low Stock Products\n3. Out of Stock Products\n");
        printf("4. Total Inventory Value\n5. Back\n");
        choice = readInt("Enter choice: ");
        switch (choice) {
            case 1: viewStock(); break;
            case 2: lowStockReport(); break;
            case 3: outOfStockReport(); break;
            case 4: inventoryValue(); break;
            case 5: break;
            default: printf("Invalid choice.\n");
        }
        if (choice != 5) pauseScreen();
    } while (choice != 5);
}

/* ---------- Module 6: Reports and Analytics ---------- */

void productReport(void) {
    showQuery("SELECT product_id,product_name,category,purchase_price,selling_price,quantity,reorder_level FROM products ORDER BY product_id");
}

void supplierReport(void) {
    showQuery("SELECT supplier_id,supplier_name,contact_person,phone,email,address FROM suppliers ORDER BY supplier_id");
}

void purchaseReport(void) {
    showQuery("SELECT p.purchase_id,p.purchase_date,s.supplier_name,p.total_amount "
              "FROM purchases p JOIN suppliers s ON p.supplier_id=s.supplier_id ORDER BY p.purchase_id");
}

void salesReport(void) {
    showQuery("SELECT sale_id,sale_date,total_amount FROM sales ORDER BY sale_id");
}

void reportsMenu(void) {
    int choice;
    do {
        printf("\n--- REPORTS AND ANALYTICS ---\n");
        printf("1. Product List Report\n2. Supplier Report\n3. Purchase Report\n");
        printf("4. Sales Report\n5. Low Stock Report\n6. Inventory Valuation Report\n7. Back\n");
        choice = readInt("Enter choice: ");
        switch (choice) {
            case 1: productReport(); break;
            case 2: supplierReport(); break;
            case 3: purchaseReport(); break;
            case 4: salesReport(); break;
            case 5: lowStockReport(); break;
            case 6: inventoryValue(); break;
            case 7: break;
            default: printf("Invalid choice.\n");
        }
        if (choice != 7) pauseScreen();
    } while (choice != 7);
}

/* ---------- Main application ---------- */

int main(void) {
    int choice;
    DBConfig dbConfig;

    printf("===============================================\n");
    printf("              ABC ELECTRONICS\n");
    printf("          INVENTORY MANAGEMENT SYSTEM\n");
    printf("             C Programming + MySQL\n");
    printf("===============================================\n");

    if (!loadDBConfig(&dbConfig, DEFAULT_CONFIG_FILE)) {
        printf("\nCould not read database settings. Check db.cfg and try again.\n");
        return 1;
    }

    if (!connectDB(&dbConfig)) {
        printf("\nCould not connect to MySQL. Check MySQL Server and db.cfg.\n");
        return 1;
    }

    do {
        printf("\n=============== MAIN MENU ===============\n");
        printf("1. Product Management\n");
        printf("2. Supplier Management\n");
        printf("3. Purchase Management\n");
        printf("4. Sales Management\n");
        printf("5. Stock Management\n");
        printf("6. Reports and Analytics\n");
        printf("7. Exit Application\n");
        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: productMenu(); break;
            case 2: supplierMenu(); break;
            case 3: purchaseMenu(); break;
            case 4: salesMenu(); break;
            case 5: stockMenu(); break;
            case 6: reportsMenu(); break;
            case 7:
                printf("Thank you for using ABC Electronics Inventory System.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7);

    closeDB();
    return 0;
}
