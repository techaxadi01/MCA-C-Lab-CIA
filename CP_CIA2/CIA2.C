#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEDICINES 100
#define MAX_SALES 100

/* Structure Definitions */
typedef struct {
    int id;
    char name[50];
    char category[30];
    int quantity;
    float unit_price;
    int exp_year;
    char classification[15];
} Medicine;

typedef struct {
    int sale_id;
    int medicine_id;
    char medicine_name[50];
    int quantity_sold;
    float unit_price;
    char customer_category[15];
    float discount_rate;
    float discount_amount;
    float total_bill;
} SaleRecord;

// Global Sales Log Tracking
SaleRecord sales_log[MAX_SALES];
int sales_count = 0;

/* Helper Logic */
void updateStockClassification(Medicine *med) {
    if (med->quantity < 10) {
        strcpy(med->classification, "Critical");
    } else if (med->quantity <= 25) {
        strcpy(med->classification, "Low");
    } else if (med->quantity <= 50) {
        strcpy(med->classification, "Normal");
    } else {
        strcpy(med->classification, "High");
    }
}

void toLowerCase(char *dest, const char *src) {
    int i = 0;
    while (src[i] != '\0') {
        if (src[i] >= 'A' && src[i] <= 'Z') {
            dest[i] = src[i] + 32;
        } else {
            dest[i] = src[i];
        }
        i++;
    }
    dest[i] = '\0';
}

/* Inventory Operations */
void addMedicine(Medicine *med) {
    printf("\n--- Add New Medicine Record ---\n");
    printf("Enter Medicine ID: ");
    scanf("%d", &med->id);
    fflush(stdin);

    printf("Enter Medicine Name: ");
    fgets(med->name, sizeof(med->name), stdin);
    med->name[strcspn(med->name, "\n")] = '\0';

    printf("Enter Category: ");
    fgets(med->category, sizeof(med->category), stdin);
    med->category[strcspn(med->category, "\n")] = '\0';

    do {
        printf("Enter Quantity Available: ");
        scanf("%d", &med->quantity);
        if (med->quantity < 0) printf("Invalid input! Quantity cannot be negative.\n");
    } while (med->quantity < 0);

    do {
        printf("Enter Unit Price: ");
        scanf("%f", &med->unit_price);
        if (med->unit_price <= 0) printf("Invalid input! Price must be greater than 0.\n");
    } while (med->unit_price <= 0);

    printf("Enter Expiration Year: ");
    scanf("%d", &med->exp_year);

    updateStockClassification(med);
    printf("-> Medicine record added successfully!\n");
}

void calculateInventoryMetrics(const Medicine inventory[], int count, 
                                float *total_val, float *avg_price, 
                                int *high_idx, int *low_idx) {
    int i;
    float sum_price = 0.0f;

    *total_val = 0.0f;
    *avg_price = 0.0f;
    *high_idx = 0;
    *low_idx = 0;

    if (count == 0) return;

    for (i = 0; i < count; i++) {
        float item_total = inventory[i].quantity * inventory[i].unit_price;
        *total_val += item_total;
        sum_price += inventory[i].unit_price;

        if (inventory[i].unit_price > inventory[*high_idx].unit_price) *high_idx = i;
        if (inventory[i].unit_price < inventory[*low_idx].unit_price) *low_idx = i;
    }

    *avg_price = sum_price / count;
}

void displayAllMedicines(const Medicine inventory[], int count) {
    int i;
    int high_idx = 0, low_idx = 0;
    float total_inventory_value = 0.0f, avg_inventory_price = 0.0f;

    if (count == 0) {
        printf("\n[Notice] No medicine records found in inventory.\n");
        return;
    }

    calculateInventoryMetrics(inventory, count, &total_inventory_value, 
                             &avg_inventory_price, &high_idx, &low_idx);

    printf("\n--- Inventory & Price Summary ---\n");
    printf("Highest Price Medicine : %s (ID: %d) - $%.2f\n", 
           inventory[high_idx].name, inventory[high_idx].id, inventory[high_idx].unit_price);
    printf("Lowest Price Medicine  : %s (ID: %d) - $%.2f\n", 
           inventory[low_idx].name, inventory[low_idx].id, inventory[low_idx].unit_price);
    printf("Average Inventory Price: $%.2f\n", avg_inventory_price);
    printf("Total Inventory Value  : $%.2f\n", total_inventory_value);

    printf("\n====================================================================================================\n");
    printf("%-6s %-20s %-15s %-8s %-10s %-12s %-10s %-12s\n", 
           "ID", "Name", "Category", "Qty", "Price", "Total Val", "Exp Year", "Status");
    printf("====================================================================================================\n");

    for (i = 0; i < count; i++) {
        float item_total = inventory[i].quantity * inventory[i].unit_price;
        printf("%-6d %-20s %-15s %-8d %-10.2f %-12.2f %-10d %-12s\n",
               inventory[i].id, inventory[i].name, inventory[i].category,
               inventory[i].quantity, inventory[i].unit_price, item_total,
               inventory[i].exp_year, inventory[i].classification);
    }
    printf("====================================================================================================\n");
}

void displayInventoryPointerStyle(const Medicine *inventory_ptr, int count) {
    int i;
    if (count == 0) {
        printf("\n[Notice] No records available for pointer traversal display.\n");
        return;
    }

    printf("\n--- Direct Pointer Traversal View ---\n");
    printf("%-6s %-20s %-15s %-8s %-10s %-12s\n", 
           "ID", "Name", "Category", "Qty", "Price", "Status");
    printf("-----------------------------------------------------------------------------\n");

    for (i = 0; i < count; i++) {
        const Medicine *current = inventory_ptr + i;
        printf("%-6d %-20s %-15s %-8d %-10.2f %-12s\n",
               current->id, current->name, current->category,
               current->quantity, current->unit_price, current->classification);
    }
}

void searchMedicine(const Medicine inventory[], int count) {
    int search_type, i, found = 0;
    int search_id;
    char search_name[50], lower_search[50], lower_item[50];

    if (count == 0) {
        printf("\n[Notice] Inventory is empty. No records to search.\n");
        return;
    }

    printf("\n--- Search Medicine ---\n");
    printf("1. Search by Medicine ID\n");
    printf("2. Search by Name\n");
    printf("Enter choice (1-2): ");
    scanf("%d", &search_type);
    fflush(stdin);

    if (search_type == 1) {
        printf("Enter Medicine ID: ");
        scanf("%d", &search_id);

        for (i = 0; i < count; i++) {
            if (inventory[i].id == search_id) {
                if (!found) {
                    printf("\n%-6s %-20s %-15s %-8s %-10s %-10s %-12s\n", 
                           "ID", "Name", "Category", "Qty", "Price", "Exp Year", "Status");
                    printf("-----------------------------------------------------------------------------\n");
                }
                printf("%-6d %-20s %-15s %-8d %-10.2f %-10d %-12s\n",
                       inventory[i].id, inventory[i].name, inventory[i].category,
                       inventory[i].quantity, inventory[i].unit_price,
                       inventory[i].exp_year, inventory[i].classification);
                found = 1;
                break;
            }
        }
        if (!found) printf("\n[Error] No medicine found matching ID: %d\n", search_id);

    } else if (search_type == 2) {
        printf("Enter Medicine Name (or part of name): ");
        fgets(search_name, sizeof(search_name), stdin);
        search_name[strcspn(search_name, "\n")] = '\0';

        toLowerCase(lower_search, search_name);

        for (i = 0; i < count; i++) {
            toLowerCase(lower_item, inventory[i].name);
            if (strstr(lower_item, lower_search) != NULL) {
                if (!found) {
                    printf("\n%-6s %-20s %-15s %-8s %-10s %-10s %-12s\n", 
                           "ID", "Name", "Category", "Qty", "Price", "Exp Year", "Status");
                    printf("-----------------------------------------------------------------------------\n");
                }
                printf("%-6d %-20s %-15s %-8d %-10.2f %-10d %-12s\n",
                       inventory[i].id, inventory[i].name, inventory[i].category,
                       inventory[i].quantity, inventory[i].unit_price,
                       inventory[i].exp_year, inventory[i].classification);
                found = 1;
            }
        }
        if (!found) printf("\n[Error] No medicine found matching name: \"%s\"\n", search_name);
    } else {
        printf("\n[Error] Invalid search choice!\n");
    }
}

void updateStockQuantity(Medicine inventory[], int count) {
    int target_id, i, found_index = -1;
    int new_qty;

    if (count == 0) {
        printf("\n[Notice] Inventory is empty. No stock to update.\n");
        return;
    }

    printf("\n--- Update Medicine Stock ---\n");
    printf("Enter Medicine ID to update: ");
    scanf("%d", &target_id);

    for (i = 0; i < count; i++) {
        if (inventory[i].id == target_id) {
            found_index = i;
            break;
        }
    }

    if (found_index == -1) {
        printf("\n[Error] Stock update failed: Medicine ID %d does not exist!\n", target_id);
        return;
    }

    printf("Current record found: %s (Current Qty: %d, Status: %s)\n", 
           inventory[found_index].name, 
           inventory[found_index].quantity, 
           inventory[found_index].classification);

    do {
        printf("Enter New Stock Quantity: ");
        scanf("%d", &new_qty);
        if (new_qty < 0) printf("Invalid input! Quantity cannot be negative.\n");
    } while (new_qty < 0);

    inventory[found_index].quantity = new_qty;
    updateStockClassification(&inventory[found_index]);

    printf("-> Stock updated successfully! New Quantity: %d | New Status: %s\n", 
           inventory[found_index].quantity, 
           inventory[found_index].classification);
}

void processSale(Medicine inventory[], int count) {
    int target_id, qty_to_buy, cat_choice, i, found_index = -1;
    float base_price = 0.0f, base_discount = 0.0f, total_discount_rate = 0.0f;
    float discount_amount = 0.0f, final_bill = 0.0f;
    char category_str[15];

    if (count == 0) {
        printf("\n[Notice] Inventory is empty. Cannot process any sales.\n");
        return;
    }

    printf("\n--- Process Sale ---\n");
    printf("Enter Medicine ID to purchase: ");
    scanf("%d", &target_id);

    for (i = 0; i < count; i++) {
        if (inventory[i].id == target_id) {
            found_index = i;
            break;
        }
    }

    if (found_index == -1) {
        printf("\n[Error] Sale failed: Medicine ID %d not found!\n", target_id);
        return;
    }

    printf("Selected Item: %s | Unit Price: $%.2f | Available Stock: %d\n",
           inventory[found_index].name,
           inventory[found_index].unit_price,
           inventory[found_index].quantity);

    if (inventory[found_index].quantity == 0) {
        printf("\n[Error] Item is completely out of stock!\n");
        return;
    }

    do {
        printf("Enter Quantity to purchase: ");
        scanf("%d", &qty_to_buy);

        if (qty_to_buy <= 0) {
            printf("Invalid quantity! Must purchase at least 1 unit.\n");
        } else if (qty_to_buy > inventory[found_index].quantity) {
            printf("Insufficient stock! Available quantity is %d units.\n", inventory[found_index].quantity);
        }
    } while (qty_to_buy <= 0 || qty_to_buy > inventory[found_index].quantity);

    printf("\n--- Select Customer Category ---\n");
    printf("1. Student (15%% Discount)\n");
    printf("2. Staff   (10%% Discount)\n");
    printf("3. Regular (No Discount)\n");
    do {
        printf("Enter Choice (1-3): ");
        scanf("%d", &cat_choice);
        if (cat_choice < 1 || cat_choice > 3) {
            printf("Invalid selection! Please choose 1, 2, or 3.\n");
        }
    } while (cat_choice < 1 || cat_choice > 3);

    switch (cat_choice) {
        case 1:
            strcpy(category_str, "Student");
            base_discount = 15.0f;
            break;
        case 2:
            strcpy(category_str, "Staff");
            base_discount = 10.0f;
            break;
        case 3:
            strcpy(category_str, "Regular");
            base_discount = 0.0f;
            break;
    }

    // Calculate base purchase subtotal
    base_price = qty_to_buy * inventory[found_index].unit_price;
    total_discount_rate = base_discount;

    // Check for $2000+ Bulk Purchase Bonus (Additional 3%)
    int bulk_bonus_applied = 0;
    if (base_price >= 2000.0f) {
        total_discount_rate += 3.0f;
        bulk_bonus_applied = 1;
    }

    discount_amount = base_price * (total_discount_rate / 100.0f);
    final_bill = base_price - discount_amount;

    inventory[found_index].quantity -= qty_to_buy;
    updateStockClassification(&inventory[found_index]);

    sales_log[sales_count].sale_id = sales_count + 101;
    sales_log[sales_count].medicine_id = inventory[found_index].id;
    strcpy(sales_log[sales_count].medicine_name, inventory[found_index].name);
    sales_log[sales_count].quantity_sold = qty_to_buy;
    sales_log[sales_count].unit_price = inventory[found_index].unit_price;
    strcpy(sales_log[sales_count].customer_category, category_str);
    sales_log[sales_count].discount_rate = total_discount_rate;
    sales_log[sales_count].discount_amount = discount_amount;
    sales_log[sales_count].total_bill = final_bill;
    sales_count++;

    printf("\n========================================================\n");
    printf("                 TRANSACTION RECEIPT                    \n");
    printf("========================================================\n");
    printf("Sale ID       : #%d\n", sales_log[sales_count - 1].sale_id);
    printf("Medicine ID   : %d\n", inventory[found_index].id);
    printf("Medicine Name : %s\n", inventory[found_index].name);
    printf("Quantity Sold : %d\n", qty_to_buy);
    printf("Unit Price    : $%.2f\n", inventory[found_index].unit_price);
    printf("Subtotal      : $%.2f\n", base_price);
    printf("Customer Type : %s (%.0f%% Base Discount)\n", category_str, base_discount);
    if (bulk_bonus_applied) {
        printf("Bulk Discount : +3%% Bonus Applied (Subtotal >= $2000)\n");
    }
    printf("Total Discount: %.0f%% (-$%.2f)\n", total_discount_rate, discount_amount);
    printf("--------------------------------------------------------\n");
    printf("FINAL BILL    : $%.2f\n", final_bill);
    printf("--------------------------------------------------------\n");
    printf("UPDATED STOCK STATUS:\n");
    printf("Remaining Qty : %d | New Stock Status: %s\n", 
           inventory[found_index].quantity, 
           inventory[found_index].classification);
    printf("========================================================\n");
}

void viewSalesHistory() {
    int i;
    float grand_total = 0.0f;

    if (sales_count == 0) {
        printf("\n[Notice] No sales transactions recorded yet.\n");
        return;
    }

    printf("\n====================================================================================================\n");
    printf("                                       SALES HISTORY RECORD                                         \n");
    printf("====================================================================================================\n");
    printf("%-8s %-8s %-18s %-6s %-10s %-10s %-10s %-12s\n", 
           "Sale ID", "Med ID", "Medicine Name", "Qty", "Unit Price", "Category", "Discount", "Total Bill");
    printf("----------------------------------------------------------------------------------------------------\n");

    for (i = 0; i < sales_count; i++) {
        printf("%-8d %-8d %-18s %-6d %-10.2f %-10s -%-9.2f %-12.2f\n",
               sales_log[i].sale_id,
               sales_log[i].medicine_id,
               sales_log[i].medicine_name,
               sales_log[i].quantity_sold,
               sales_log[i].unit_price,
               sales_log[i].customer_category,
               sales_log[i].discount_amount,
               sales_log[i].total_bill);
        grand_total += sales_log[i].total_bill;
    }

    printf("====================================================================================================\n");
    printf("Total Transactions: %d | Grand Net Sales Revenue: $%.2f\n", sales_count, grand_total);
    printf("====================================================================================================\n");
}

/* CSV Handling Operations */
void exportInventoryCSV(const Medicine inventory[], int count) {
    int i;
    FILE *fp = fopen("inventory_export.csv", "w");

    if (fp == NULL) {
        printf("\n[Error] Unable to create 'inventory_export.csv'.\n");
        return;
    }

    fprintf(fp, "ID,Name,Category,Quantity,UnitPrice,ExpYear,Status\n");

    for (i = 0; i < count; i++) {
        fprintf(fp, "%d,\"%s\",\"%s\",%d,%.2f,%d,\"%s\"\n",
                inventory[i].id, inventory[i].name, inventory[i].category,
                inventory[i].quantity, inventory[i].unit_price,
                inventory[i].exp_year, inventory[i].classification);
    }

    fclose(fp);
    printf("\n[Success] Inventory exported to 'inventory_export.csv' (%d records).\n", count);
}

void exportSalesCSV() {
    int i;
    FILE *fp = fopen("sales_export.csv", "w");

    if (fp == NULL) {
        printf("\n[Error] Unable to create 'sales_export.csv'.\n");
        return;
    }

    fprintf(fp, "SaleID,MedicineID,MedicineName,QuantitySold,UnitPrice,Category,DiscountRate,DiscountAmount,TotalBill\n");

    for (i = 0; i < sales_count; i++) {
        fprintf(fp, "%d,%d,\"%s\",%d,%.2f,\"%s\",%.2f,%.2f,%.2f\n",
                sales_log[i].sale_id, sales_log[i].medicine_id, sales_log[i].medicine_name,
                sales_log[i].quantity_sold, sales_log[i].unit_price, sales_log[i].customer_category,
                sales_log[i].discount_rate, sales_log[i].discount_amount, sales_log[i].total_bill);
    }

    fclose(fp);
    printf("\n[Success] Sales history exported to 'sales_export.csv' (%d records).\n", sales_count);
}

void importInventoryCSV(Medicine inventory[], int *count) {
    FILE *fp = fopen("inventory_export.csv", "r");
    char line[256];
    int imported_count = 0;

    if (fp == NULL) {
        printf("\n[Error] Import Error: 'inventory_export.csv' not found.\n");
        return;
    }

    // Skip Header Line
    if (fgets(line, sizeof(line), fp) == NULL) {
        printf("\n[Error] Import Error: File is empty.\n");
        fclose(fp);
        return;
    }

    while (fgets(line, sizeof(line), fp) != NULL && *count < MAX_MEDICINES) {
        line[strcspn(line, "\r\n")] = '\0'; // Strip trailing newline/return characters

        if (strlen(line) == 0) continue; // Skip blank lines

        Medicine temp;
        char *token;
        int field = 0;

        token = strtok(line, ",");
        while (token != NULL) {
            // Strip surrounding quotes if present
            if (token[0] == '"') {
                token++;
                size_t len = strlen(token);
                if (len > 0 && token[len - 1] == '"') {
                    token[len - 1] = '\0';
                }
            }

            switch (field) {
                case 0: temp.id = atoi(token); break;
                case 1: strncpy(temp.name, token, sizeof(temp.name) - 1); temp.name[sizeof(temp.name) - 1] = '\0'; break;
                case 2: strncpy(temp.category, token, sizeof(temp.category) - 1); temp.category[sizeof(temp.category) - 1] = '\0'; break;
                case 3: temp.quantity = atoi(token); break;
                case 4: temp.unit_price = (float)atof(token); break;
                case 5: temp.exp_year = atoi(token); break;
                case 6: strncpy(temp.classification, token, sizeof(temp.classification) - 1); temp.classification[sizeof(temp.classification) - 1] = '\0'; break;
            }
            token = strtok(NULL, ",");
            field++;
        }

        if (field >= 6) { // Minimum required fields parsed
            updateStockClassification(&temp);
            inventory[*count] = temp;
            (*count)++;
            imported_count++;
        }
    }

    fclose(fp);
    printf("\n[Success] Imported %d record(s) from 'inventory_export.csv'. Total records: %d.\n", imported_count, *count);
}

void autoExportOnExit(const Medicine inventory[], int count) {
    printf("\n--- Executing Auto-Save Routine ---\n");
    if (count > 0) exportInventoryCSV(inventory, count);
    else printf("[Notice] No inventory data to auto-export.\n");

    if (sales_count > 0) exportSalesCSV();
    else printf("[Notice] No sales history to auto-export.\n");
}

void displayMenu() {
    printf("\n=== Campus Medical Store Inventory Management System ===\n");
    printf("1. Add Medicine Record\n");
    printf("2. Display Inventory Records\n");
    printf("3. Search for Medicine\n");
    printf("4. Process Sale (Student/Staff & Bulk Discount)\n");
    printf("5. Update Stock Quantity\n");
    printf("6. View Sales History\n");
    printf("7. Display Inventory (Pointer Style Traversal)\n");
    printf("8. Export Inventory and Sales to CSV\n");
    printf("9. Import Inventory from CSV File\n");
    printf("10. Exit Application\n");
    printf("\nEnter choice (1-10): ");
}

int main() {
    Medicine inventory[MAX_MEDICINES];
    int med_count = 0;
    int choice = 0;

    while (choice != 10) {
        displayMenu();

        if (scanf("%d", &choice) != 1) {
            printf("\n[Error] Invalid choice! Please enter a valid number.\n");
            fflush(stdin);
            continue;
        }

        switch (choice) {
            case 1:
                if (med_count < MAX_MEDICINES) {
                    addMedicine(&inventory[med_count]);
                    med_count++;
                } else {
                    printf("\n[Error] Storage Limit Reached!\n");
                }
                break;
            case 2:
                displayAllMedicines(inventory, med_count);
                break;
            case 3:
                searchMedicine(inventory, med_count);
                break;
            case 4:
                processSale(inventory, med_count);
                break;
            case 5:
                updateStockQuantity(inventory, med_count);
                break;
            case 6:
                viewSalesHistory();
                break;
            case 7:
                displayInventoryPointerStyle(inventory, med_count);
                break;
            case 8:
                printf("\n--- Manual CSV Export ---\n");
                exportInventoryCSV(inventory, med_count);
                exportSalesCSV();
                break;
            case 9:
                printf("\n--- Manual CSV Import ---\n");
                importInventoryCSV(inventory, &med_count);
                break;
            case 10:
                autoExportOnExit(inventory, med_count);
                printf("\nExiting program. All data saved. Goodbye!\n");
                break;
            default:
                printf("\n[Error] Invalid option! Pick between 1 and 10.\n");
        }
    }

    return 0;
}

