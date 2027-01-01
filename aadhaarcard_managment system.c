#include <stdio.h>
#include <string.h>
#include <mysql.h>
int main() {
    MYSQL *conn = mysql_init(NULL);
    if (conn == NULL) {
        printf("Error: Unable to initialize MySQL connection.\n");
        return 1;
    }
    if (!mysql_real_connect(conn, "127.0.0.1", "root", "dewesh", "aadhaar_db", 3306, NULL, 0)) { // Note :-- Write your password in place of dewesh
        printf("Database Connection Failed: %s\n", mysql_error(conn));
        mysql_close(conn);
        return 1;
    }
    printf("Connected to the MySQL database successfully.\n");
    int choice, sub_choice, status_opt;
    char id[20], name[50], dob[15], gender[15], address[100], mobile[15], key[50], status_val[20];
    char query[512], hist_query[256], line[300];
    while (1) {
        printf("\n=== Aadhaar Management System ===\n");
        printf("1. Register New Citizen\n");
        printf("2. View All Citizens\n");
        printf("3. Update Personal Details\n");
        printf("4. Update Address\n");
        printf("5. Update Mobile Number\n");
        printf("6. Update Enrollment / Aadhaar Status\n");
        printf("7. Delete Citizen Record\n");
        printf("8. Search Records (ID / Name / Mobile)\n");
        printf("9. Sort Records (Name / ID / DOB)\n");
        printf("10. View Reports\n");
        printf("11. View Record History\n");
        printf("12. File Management (Export / Read Backup)\n");
        printf("13. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        if (choice == 1) {
            printf("Enter Simulated Aadhaar ID (without spaces): ");
            scanf("%19s", id);
            sprintf(query, "SELECT aadhaar_id FROM citizens WHERE aadhaar_id='%s'", id);
            if (mysql_query(conn, query) == 0) {
                MYSQL_RES *res = mysql_store_result(conn);
                if (res != NULL) {
                    int exists = (mysql_num_rows(res) > 0);
                    mysql_free_result(res);
                    if (exists) {
                        printf("Error: Duplicate Aadhaar ID. This ID already exists.\n");
                        continue;
                    }
                }
            }
            printf("Enter Name (without spaces): ");
            scanf("%49s", name);
            printf("Enter DOB (YYYY-MM-DD): ");
            scanf("%14s", dob);
            printf("Enter Gender (Male/Female/Other): ");
            scanf("%14s", gender);
            printf("Enter Address (without spaces): ");
            scanf("%99s", address);
            printf("Enter Mobile Number: ");
            scanf("%14s", mobile);
            sprintf(query, "INSERT INTO citizens (aadhaar_id, name, dob, gender, address, mobile, enroll_status, aadhaar_status) VALUES ('%s', '%s', '%s', '%s', '%s', '%s', 'Pending', 'Active')", id, name, dob, gender, address, mobile);
            if (mysql_query(conn, query)) {
                printf("Error registering citizen: %s\n", mysql_error(conn));
            } else {
                sprintf(hist_query, "INSERT INTO record_history (aadhaar_id, action_desc) VALUES ('%s', 'New Citizen Registered')", id);
                mysql_query(conn, hist_query);
                printf("Citizen record saved to database successfully.\n");
            }
        } else if (choice == 2) {
            if (mysql_query(conn, "SELECT aadhaar_id, name, dob, gender, address, mobile, enroll_status, aadhaar_status FROM citizens")) {
                printf("Error retrieving records: %s\n", mysql_error(conn));
            } else {
                MYSQL_RES *res = mysql_store_result(conn);
                if (res != NULL) {
                    MYSQL_ROW row;
                    printf("\n%-12s | %-14s | %-10s | %-7s | %-14s | %-12s | %-10s | %-10s\n", "Aadhaar ID", "Name", "DOB", "Gender", "Address", "Mobile", "Enroll", "Status");
                    printf("---------------------------------------------------------------------------------------------------------\n");
                    while ((row = mysql_fetch_row(res))) {
                        printf("%-12s | %-14s | %-10s | %-7s | %-14s | %-12s | %-10s | %-10s\n", row[0], row[1], row[2], row[3], row[4], row[5], row[6], row[7]);
                    }
                    mysql_free_result(res);
                }
            }
        } else if (choice == 3) {
            printf("Enter Aadhaar ID to update: ");
            scanf("%19s", id);
            printf("Enter New Name (without spaces): ");
            scanf("%49s", name);
            printf("Enter New DOB (YYYY-MM-DD): ");
            scanf("%14s", dob);
            printf("Enter New Gender (Male/Female/Other): ");
            scanf("%14s", gender);
            sprintf(query, "UPDATE citizens SET name='%s', dob='%s', gender='%s' WHERE aadhaar_id='%s'", name, dob, gender, id);
            if (mysql_query(conn, query)) {
                printf("Error updating record: %s\n", mysql_error(conn));
            } else if (mysql_affected_rows(conn) == 0) {
                printf("No matching record found or no changes made.\n");
            } else {
                sprintf(hist_query, "INSERT INTO record_history (aadhaar_id, action_desc) VALUES ('%s', 'Personal Details Updated')", id);
                mysql_query(conn, hist_query);
                printf("Personal details updated successfully.\n");
            }
        } else if (choice == 4) {
            printf("Enter Aadhaar ID for Address Update: ");
            scanf("%19s", id);
            printf("Enter New Address (without spaces): ");
            scanf("%99s", address);
            sprintf(query, "UPDATE citizens SET address='%s' WHERE aadhaar_id='%s'", address, id);
            if (mysql_query(conn, query)) {
                printf("Error updating address: %s\n", mysql_error(conn));
            } else if (mysql_affected_rows(conn) == 0) {
                printf("No matching record found or no changes made.\n");
            } else {
                sprintf(hist_query, "INSERT INTO record_history (aadhaar_id, action_desc) VALUES ('%s', 'Address Updated')", id);
                mysql_query(conn, hist_query);
                printf("Address updated successfully.\n");
            }
        } else if (choice == 5) {
            printf("Enter Aadhaar ID for Mobile Update: ");
            scanf("%19s", id);
            printf("Enter New Mobile Number: ");
            scanf("%14s", mobile);
            sprintf(query, "UPDATE citizens SET mobile='%s' WHERE aadhaar_id='%s'", mobile, id);
            if (mysql_query(conn, query)) {
                printf("Error updating mobile number: %s\n", mysql_error(conn));
            } else if (mysql_affected_rows(conn) == 0) {
                printf("No matching record found or no changes made.\n");
            } else {
                sprintf(hist_query, "INSERT INTO record_history (aadhaar_id, action_desc) VALUES ('%s', 'Mobile Number Updated')", id);
                mysql_query(conn, hist_query);
                printf("Mobile number updated successfully.\n");
            }
        } else if (choice == 6) {
            printf("Enter Aadhaar ID: ");
            scanf("%19s", id);
            printf("1. Update Enrollment Status\n2. Update Aadhaar Status\nEnter choice: ");
            scanf("%d", &sub_choice);
            if (sub_choice == 1) {
                printf("1. Pending  2. Approved  3. Rejected\nSelect status: ");
                scanf("%d", &status_opt);
                if (status_opt == 1) strcpy(status_val, "Pending");
                else if (status_opt == 2) strcpy(status_val, "Approved");
                else if (status_opt == 3) strcpy(status_val, "Rejected");
                else { printf("Invalid status option.\n"); continue; }
                sprintf(query, "UPDATE citizens SET enroll_status='%s' WHERE aadhaar_id='%s'", status_val, id);
                sprintf(hist_query, "INSERT INTO record_history (aadhaar_id, action_desc) VALUES ('%s', 'Enrollment Status Updated to %s')", id, status_val);
            } else if (sub_choice == 2) {
                printf("1. Active  2. Inactive  3. Suspended\nSelect status: ");
                scanf("%d", &status_opt);
                if (status_opt == 1) strcpy(status_val, "Active");
                else if (status_opt == 2) strcpy(status_val, "Inactive");
                else if (status_opt == 3) strcpy(status_val, "Suspended");
                else { printf("Invalid status option.\n"); continue; }
                sprintf(query, "UPDATE citizens SET aadhaar_status='%s' WHERE aadhaar_id='%s'", status_val, id);
                sprintf(hist_query, "INSERT INTO record_history (aadhaar_id, action_desc) VALUES ('%s', 'Aadhaar Status Updated to %s')", id, status_val);
            } else {
                printf("Invalid choice.\n");
                continue;
            }
            if (mysql_query(conn, query)) {
                printf("Error updating status: %s\n", mysql_error(conn));
            } else if (mysql_affected_rows(conn) == 0) {
                printf("No matching record found or no changes made.\n");
            } else {
                mysql_query(conn, hist_query);
                printf("Status updated successfully.\n");
            }
        } else if (choice == 7) {
            printf("Enter Aadhaar ID to delete: ");
            scanf("%19s", id);
            sprintf(query, "DELETE FROM citizens WHERE aadhaar_id='%s'", id);
            if (mysql_query(conn, query)) {
                printf("Error deleting record: %s\n", mysql_error(conn));
            } else if (mysql_affected_rows(conn) == 0) {
                printf("No matching record found.\n");
            } else {
                sprintf(hist_query, "INSERT INTO record_history (aadhaar_id, action_desc) VALUES ('%s', 'Citizen Record Deleted')", id);
                mysql_query(conn, hist_query);
                printf("Citizen record deleted successfully.\n");
            }
        } else if (choice == 8) {
            printf("Search by: 1. Aadhaar ID  2. Name  3. Mobile\nEnter choice: ");
            scanf("%d", &sub_choice);
            printf("Enter search value (without spaces): ");
            scanf("%49s", key);
            if (sub_choice == 1) sprintf(query, "SELECT aadhaar_id, name, dob, gender, address, mobile, enroll_status, aadhaar_status FROM citizens WHERE aadhaar_id='%s'", key);
            else if (sub_choice == 2) sprintf(query, "SELECT aadhaar_id, name, dob, gender, address, mobile, enroll_status, aadhaar_status FROM citizens WHERE name LIKE '%%%s%%'", key);
            else if (sub_choice == 3) sprintf(query, "SELECT aadhaar_id, name, dob, gender, address, mobile, enroll_status, aadhaar_status FROM citizens WHERE mobile='%s'", key);
            else { printf("Invalid choice.\n"); continue; }
            if (mysql_query(conn, query)) {
                printf("Error searching records: %s\n", mysql_error(conn));
            } else {
                MYSQL_RES *res = mysql_store_result(conn);
                if (res != NULL) {
                    if (mysql_num_rows(res) == 0) {
                        printf("No matching records found.\n");
                    } else {
                        MYSQL_ROW row;
                        while ((row = mysql_fetch_row(res))) {
                            printf("\n--- Citizen Record ---\n");
                            printf("Aadhaar ID        : %s\n", row[0]);
                            printf("Name              : %s\n", row[1]);
                            printf("DOB               : %s\n", row[2]);
                            printf("Gender            : %s\n", row[3]);
                            printf("Address           : %s\n", row[4]);
                            printf("Mobile            : %s\n", row[5]);
                            printf("Enrollment Status : %s\n", row[6]);
                            printf("Aadhaar Status    : %s\n", row[7]);
                        }
                    }
                    mysql_free_result(res);
                }
            }
        } else if (choice == 9) {
            printf("Sort by: 1. Name  2. Aadhaar ID  3. DOB\nEnter choice: ");
            scanf("%d", &sub_choice);
            if (sub_choice == 1) strcpy(query, "SELECT aadhaar_id, name, dob, gender, address, mobile, enroll_status, aadhaar_status FROM citizens ORDER BY name ASC");
            else if (sub_choice == 2) strcpy(query, "SELECT aadhaar_id, name, dob, gender, address, mobile, enroll_status, aadhaar_status FROM citizens ORDER BY aadhaar_id ASC");
            else if (sub_choice == 3) strcpy(query, "SELECT aadhaar_id, name, dob, gender, address, mobile, enroll_status, aadhaar_status FROM citizens ORDER BY dob ASC");
            else { printf("Invalid choice.\n"); continue; }
            if (mysql_query(conn, query)) {
                printf("Error sorting records: %s\n", mysql_error(conn));
            } else {
                MYSQL_RES *res = mysql_store_result(conn);
                if (res != NULL) {
                    MYSQL_ROW row;
                    printf("\n%-12s | %-14s | %-10s | %-7s | %-14s | %-12s | %-10s | %-10s\n", "Aadhaar ID", "Name", "DOB", "Gender", "Address", "Mobile", "Enroll", "Status");
                    printf("---------------------------------------------------------------------------------------------------------\n");
                    while ((row = mysql_fetch_row(res))) {
                        printf("%-12s | %-14s | %-10s | %-7s | %-14s | %-12s | %-10s | %-10s\n", row[0], row[1], row[2], row[3], row[4], row[5], row[6], row[7]);
                    }
                    mysql_free_result(res);
                }
            }
        } else if (choice == 10) {
            if (mysql_query(conn, "SELECT COUNT(*), SUM(aadhaar_status='Active'), SUM(aadhaar_status='Inactive'), SUM(aadhaar_status='Suspended'), SUM(enroll_status='Pending'), SUM(enroll_status='Approved'), SUM(enroll_status='Rejected') FROM citizens")) {
                printf("Error generating report: %s\n", mysql_error(conn));
            } else {
                MYSQL_RES *res = mysql_store_result(conn);
                if (res != NULL) {
                    MYSQL_ROW row = mysql_fetch_row(res);
                    if (row != NULL) {
                        printf("\n--- Aadhaar System Reports ---\n");
                        printf("Total Registrations : %s\n", row[0] ? row[0] : "0");
                        printf("Active              : %s\n", row[1] ? row[1] : "0");
                        printf("Inactive            : %s\n", row[2] ? row[2] : "0");
                        printf("Suspended           : %s\n", row[3] ? row[3] : "0");
                        printf("Pending Enrollment  : %s\n", row[4] ? row[4] : "0");
                        printf("Approved Enrollment : %s\n", row[5] ? row[5] : "0");
                        printf("Rejected Enrollment : %s\n", row[6] ? row[6] : "0");
                    }
                    mysql_free_result(res);
                }
            }
        } else if (choice == 11) {
            if (mysql_query(conn, "SELECT log_id, aadhaar_id, action_desc, action_time FROM record_history ORDER BY log_id DESC")) {
                printf("Error retrieving history: %s\n", mysql_error(conn));
            } else {
                MYSQL_RES *res = mysql_store_result(conn);
                if (res != NULL) {
                    MYSQL_ROW row;
                    printf("\n%-6s | %-12s | %-32s | %-20s\n", "Log ID", "Aadhaar ID", "Action", "Timestamp");
                    printf("--------------------------------------------------------------------------------\n");
                    while ((row = mysql_fetch_row(res))) {
                        printf("%-6s | %-12s | %-32s | %-20s\n", row[0], row[1], row[2], row[3]);
                    }
                    mysql_free_result(res);
                }
            }
        } else if (choice == 12) {
            printf("1. Export Records to File (backup.txt)\n2. Read Records from File\nEnter choice: ");
            scanf("%d", &sub_choice);
            if (sub_choice == 1) {
                if (mysql_query(conn, "SELECT aadhaar_id, name, dob, gender, address, mobile, enroll_status, aadhaar_status FROM citizens")) {
                    printf("Error retrieving records: %s\n", mysql_error(conn));
                } else {
                    MYSQL_RES *res = mysql_store_result(conn);
                    FILE *fp = fopen("backup.txt", "w");
                    if (res != NULL && fp != NULL) {
                        MYSQL_ROW row;
                        while ((row = mysql_fetch_row(res))) {
                            fprintf(fp, "%s | %s | %s | %s | %s | %s | %s | %s\n", row[0], row[1], row[2], row[3], row[4], row[5], row[6], row[7]);
                        }
                        fclose(fp);
                        mysql_free_result(res);
                        printf("Records exported to backup.txt successfully.\n");
                    } else {
                        if (fp != NULL) fclose(fp);
                        if (res != NULL) mysql_free_result(res);
                        printf("Error opening backup file.\n");
                    }
                }
            } else if (sub_choice == 2) {
                FILE *fp = fopen("backup.txt", "r");
                if (fp == NULL) {
                    printf("backup.txt not found. Please export records first.\n");
                } else {
                    printf("\n--- Backup File Contents ---\n");
                    while (fgets(line, sizeof(line), fp)) {
                        printf("%s", line);
                    }
                    fclose(fp);
                }
            } else {
                printf("Invalid choice.\n");
            }
        } else if (choice == 13) {
            printf("Exiting the program.\n");
            break;
        } else {
            printf("Invalid choice. Please enter a valid option.\n");
        }
    }
    mysql_close(conn);
    return 0;
}
