
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BILLS 1000
#define NAME_SIZE 50
#define MONTH_SIZE 20
#define DATE_SIZE 15

#define FILE_NAME "electricity_bills.txt"
#define TRANSACTION_FILE "payment_transactions.txt"

typedef struct {
  int id;
  char name[NAME_SIZE];
  char month[MONTH_SIZE];

  float units;
  float energy;
  float fixed;
  float surcharge;
  float total;

  char paymentStatus[20];
  char billDate[DATE_SIZE];
  char dueDate[DATE_SIZE];
} Customer;

Customer bills[MAX_BILLS];
int billCount = 0;
int transactionCounter = 1;

void loadBills(void);
int saveBills(void);
void createBill(void);
void showAll(void);
void searchBill(void);
void deleteBill(void);
void editBill(void);
void paymentMenu(void);
void onlinePayment(int index);
void cashPayment(int index);
void generateReceipt(int index);
void sortBills(void);
void monthlyAnalytics(void);
void generateReports(void);

int findIndex(int id);
int idExists(int id);

void calculate(Customer* c);
void displayBill(Customer c);
void getCurrentDate(char date[]);
void addDays(char date[], int days);
int compareDates(char date1[], char date2[]);
void getPaymentStatus(Customer c, char result[]);
void logTransaction(Customer c, char method[], char txnID[]);
void printHeader(void);

void readLine(char text[], int size);
int readInt(char message[]);
float readFloat(char message[]);

int main(void) {
  int choice;

  loadBills();

  while (1) {
    printHeader();

    printf("\n 1. Create New Bill");
    printf("\n 2. Show All Bills");
    printf("\n 3. Search Customer");
    printf("\n 4. Delete Customer");
    printf("\n 5. Edit Customer");
    printf("\n 6. Payment Management");
    printf("\n 7. Generate Bill Receipt");
    printf("\n 8. Sort Records");
    printf("\n 9. Monthly Analytics");
    printf("\n10. Generate Reports");
    printf("\n11. Exit");

    printf("\n\n========================================\n");

    choice = readInt("Enter your choice: ");

    switch (choice) {
      case 1:
        createBill();
        break;

      case 2:
        showAll();
        break;

      case 3:
        searchBill();
        break;

      case 4:
        deleteBill();
        break;

      case 5:
        editBill();
        break;

      case 6:
        paymentMenu();
        break;

      case 7: {
        int id = readInt("Enter Customer ID: ");
        int index = findIndex(id);

        if (index != -1)
          generateReceipt(index);
        else
          printf("\nCustomer not found.\n");

        break;
      }

      case 8:
        sortBills();
        break;

      case 9:
        monthlyAnalytics();
        break;

      case 10:
        generateReports();
        break;

      case 11:
        if (saveBills()) printf("\nRecords saved successfully.\n");

        printf("\nThank you for using the system!\n");
        return 0;

      default:
        printf("\nInvalid choice. Please try again.\n");
    }

    printf("\nPress Enter to continue...");
    getchar();
  }
}

void printHeader(void) {
  printf("\n\n============================================\n");
  printf("       ELECTRICITY BILL MANAGEMENT\n");
  printf("============================================\n");
}

void readLine(char text[], int size) {
  int ch;

  if (fgets(text, size, stdin) != NULL) {
    if (strchr(text, '\n') != NULL) {
      text[strcspn(text, "\n")] = '\0';
    } else {
      while ((ch = getchar()) != '\n' && ch != EOF);
    }
  } else {
    text[0] = '\0';
  }
}

int readInt(char message[]) {
  char input[100];
  int value;
  char extra;

  while (1) {
    printf("%s", message);
    readLine(input, sizeof(input));

    if (sscanf(input, "%d %c", &value, &extra) == 1) return value;

    printf("Invalid input. Please enter a number.\n");
  }
}

float readFloat(char message[]) {
  char input[100];
  float value;
  char extra;

  while (1) {
    printf("%s", message);
    readLine(input, sizeof(input));

    if (sscanf(input, "%f %c", &value, &extra) == 1 && isfinite(value) &&
        value >= 0) {
      return value;
    }

    printf("Invalid input. Enter a valid positive number.\n");
  }
}

void getCurrentDate(char date[]) {
  time_t now = time(NULL);
  struct tm* current = localtime(&now);

  if (current != NULL)
    strftime(date, DATE_SIZE, "%d-%m-%Y", current);
  else
    strcpy(date, "N/A");
}

void addDays(char date[], int days) {
  int d, m, y;

  if (sscanf(date, "%d-%d-%d", &d, &m, &y) != 3) return;

  struct tm t = {0};

  t.tm_mday = d + days;
  t.tm_mon = m - 1;
  t.tm_year = y - 1900;
  t.tm_isdst = -1;

  if (mktime(&t) == -1) return;

  strftime(date, DATE_SIZE, "%d-%m-%Y", &t);
}

int compareDates(char date1[], char date2[]) {
  int d1, m1, y1;
  int d2, m2, y2;

  if (sscanf(date1, "%d-%d-%d", &d1, &m1, &y1) != 3 ||
      sscanf(date2, "%d-%d-%d", &d2, &m2, &y2) != 3)
    return 0;

  if (y1 != y2) return y1 > y2 ? 1 : -1;

  if (m1 != m2) return m1 > m2 ? 1 : -1;

  if (d1 != d2) return d1 > d2 ? 1 : -1;

  return 0;
}

/* Checks the current payment status */
void getPaymentStatus(Customer c, char result[]) {
  char today[DATE_SIZE];

  if (strcmp(c.paymentStatus, "Paid") == 0) {
    strcpy(result, "Paid");
    return;
  }

  getCurrentDate(today);

  if (strcmp(c.dueDate, "N/A") != 0 && compareDates(today, c.dueDate) > 0) {
    strcpy(result, "Overdue");
  } else {
    strcpy(result, "Unpaid");
  }
}

void calculate(Customer* c) {
  if (c->units <= 100)
    c->energy = c->units * 1.50;

  else if (c->units <= 200)
    c->energy = 150 + (c->units - 100) * 2.50;

  else if (c->units <= 300)
    c->energy = 400 + (c->units - 200) * 4.00;

  else
    c->energy = 800 + (c->units - 300) * 6.00;

  c->fixed = 50;

  if (c->energy > 500)
    c->surcharge = c->energy * 0.10;
  else
    c->surcharge = 0;

  c->total = c->energy + c->fixed + c->surcharge;
}

int findIndex(int id) {
  int i;

  for (i = 0; i < billCount; i++) {
    if (bills[i].id == id) return i;
  }

  return -1;
}

int idExists(int id) { return findIndex(id) != -1; }

void loadBills(void) {
  FILE* fp = fopen(FILE_NAME, "r");
  char line[500];

  if (fp == NULL) return;

  while (fgets(line, sizeof(line), fp) != NULL && billCount < MAX_BILLS) {
    Customer c = {0};
    int count;

    count = sscanf(
        line, "%d|%49[^|]|%19[^|]|%f|%f|%f|%f|%f|%19[^|]|%14[^|]|%14[^\n]",
        &c.id, c.name, c.month, &c.units, &c.energy, &c.fixed, &c.surcharge,
        &c.total, c.paymentStatus, c.billDate, c.dueDate);

    if (count != 11) {
      memset(&c, 0, sizeof(c));

      count = sscanf(line, "%d|%49[^|]|%19[^|]|%f|%f|%f|%f|%f|%19[^\n]", &c.id,
                     c.name, c.month, &c.units, &c.energy, &c.fixed,
                     &c.surcharge, &c.total, c.paymentStatus);

      if (count == 9) {
        strcpy(c.billDate, "N/A");
        strcpy(c.dueDate, "N/A");
      } else {
        memset(&c, 0, sizeof(c));

        count = sscanf(line, "%d|%49[^|]|%f|%f|%f|%f|%f", &c.id, c.name,
                       &c.units, &c.energy, &c.fixed, &c.surcharge, &c.total);

        if (count != 7) continue;

        strcpy(c.month, "Unknown");
        strcpy(c.paymentStatus, "Unpaid");
        strcpy(c.billDate, "N/A");
        strcpy(c.dueDate, "N/A");
      }
    }

    if (findIndex(c.id) == -1) bills[billCount++] = c;
  }

  fclose(fp);
}

/* Saves all customer records safely */
int saveBills(void) {
  FILE* fp = fopen("electricity_temp.txt", "w");

  if (fp == NULL) {
    printf("\nUnable to save records.\n");
    return 0;
  }

  int i;
  int saveError = 0;

  for (i = 0; i < billCount; i++) {
    if (fprintf(fp, "%d|%s|%s|%.2f|%.2f|%.2f|%.2f|%.2f|%s|%s|%s\n", bills[i].id,
                bills[i].name, bills[i].month, bills[i].units, bills[i].energy,
                bills[i].fixed, bills[i].surcharge, bills[i].total,
                bills[i].paymentStatus, bills[i].billDate,
                bills[i].dueDate) < 0) {
      saveError = 1;
      break;
    }
  }

  if (fclose(fp) != 0) saveError = 1;

  if (saveError) {
    remove("electricity_temp.txt");
    printf("\nError writing records.\n");
    return 0;
  }

  FILE* old = fopen(FILE_NAME, "r");
  int hasOldFile = (old != NULL);

  if (old != NULL) fclose(old);

  if (hasOldFile) {
    remove("electricity_backup.txt");

    if (rename(FILE_NAME, "electricity_backup.txt") != 0) {
      remove("electricity_temp.txt");
      printf("\nUnable to create backup file.\n");
      return 0;
    }
  }

  if (rename("electricity_temp.txt", FILE_NAME) != 0) {
    printf("\nUnable to update the data file.\n");

    if (hasOldFile) rename("electricity_backup.txt", FILE_NAME);

    return 0;
  }

  return 1;
}

void createBill(void) {
  Customer c = {0};

  if (billCount >= MAX_BILLS) {
    printf("\nStorage limit reached.\n");
    return;
  }

  printf("\n========== CREATE NEW BILL ==========\n");

  c.id = readInt("Enter Customer ID: ");

  if (idExists(c.id)) {
    printf("\nCustomer ID already exists.\n");
    return;
  }

  printf("Enter Customer Name: ");
  readLine(c.name, NAME_SIZE);

  if (strlen(c.name) == 0 || strchr(c.name, '|') != NULL) {
    printf("\nInvalid customer name.\n");
    return;
  }

  printf("Enter Billing Month: ");
  readLine(c.month, MONTH_SIZE);

  if (strlen(c.month) == 0 || strchr(c.month, '|') != NULL) {
    printf("\nInvalid billing month.\n");
    return;
  }

  c.units = readFloat("Enter Units Consumed: ");

  calculate(&c);

  getCurrentDate(c.billDate);

  strcpy(c.dueDate, c.billDate);
  addDays(c.dueDate, 14);

  strcpy(c.paymentStatus, "Unpaid");

  bills[billCount++] = c;

  if (saveBills()) {
    printf("\nBill created successfully!\n");
    displayBill(c);
  } else {
    billCount--;
    printf("\nBill could not be saved.\n");
  }
}

/* Displays complete bill details */
void displayBill(Customer c) {
  char status[20];

  getPaymentStatus(c, status);

  printf("\n----------------------------------------\n");
  printf("Customer ID    : %d\n", c.id);
  printf("Customer Name  : %s\n", c.name);
  printf("Billing Month  : %s\n", c.month);
  printf("Units Consumed : %.2f\n", c.units);
  printf("Energy Charges : Rs. %.2f\n", c.energy);
  printf("Fixed Charges  : Rs. %.2f\n", c.fixed);
  printf("Surcharge      : Rs. %.2f\n", c.surcharge);
  printf("Total Amount   : Rs. %.2f\n", c.total);
  printf("Bill Date      : %s\n", c.billDate);
  printf("Due Date       : %s\n", c.dueDate);
  printf("Payment Status : %s\n", status);
  printf("----------------------------------------\n");
}

void showAll(void) {
  int i;

  if (billCount == 0) {
    printf("\nNo records found.\n");
    return;
  }

  printf("\n========== ALL CUSTOMER BILLS ==========\n");

  for (i = 0; i < billCount; i++) displayBill(bills[i]);
}

void searchBill(void) {
  int id = readInt("\nEnter Customer ID to search: ");
  int index = findIndex(id);

  if (index == -1) {
    printf("\nCustomer not found.\n");
    return;
  }

  displayBill(bills[index]);
}

void deleteBill(void) {
  int id = readInt("\nEnter Customer ID to delete: ");
  int index = findIndex(id);

  if (index == -1) {
    printf("\nCustomer not found.\n");
    return;
  }

  displayBill(bills[index]);

  char confirm[10];

  printf("\nAre you sure you want to delete? (Y/N): ");
  readLine(confirm, sizeof(confirm));

  if (strcmp(confirm, "Y") != 0 && strcmp(confirm, "y") != 0) {
    printf("\nDeletion cancelled.\n");
    return;
  }

  Customer deleted = bills[index];

  int i;

  for (i = index; i < billCount - 1; i++) bills[i] = bills[i + 1];

  billCount--;

  if (saveBills()) {
    printf("\nCustomer deleted successfully.\n");
  } else {
    for (i = billCount; i > index; i--) bills[i] = bills[i - 1];

    bills[index] = deleted;
    billCount++;

    printf("\nDeletion failed. Record restored.\n");
  }
}

void editBill(void) {
  int id = readInt("\nEnter Customer ID to edit: ");
  int index = findIndex(id);

  if (index == -1) {
    printf("\nCustomer not found.\n");
    return;
  }

  Customer old = bills[index];

  printf("\nCurrent Details:\n");
  displayBill(old);

  printf("\nEnter New Customer Name: ");
  readLine(bills[index].name, NAME_SIZE);

  if (strlen(bills[index].name) == 0 ||
      strchr(bills[index].name, '|') != NULL) {
    bills[index] = old;
    printf("\nInvalid name. Changes cancelled.\n");
    return;
  }

  printf("Enter New Billing Month: ");
  readLine(bills[index].month, MONTH_SIZE);

  if (strlen(bills[index].month) == 0 ||
      strchr(bills[index].month, '|') != NULL) {
    bills[index] = old;
    printf("\nInvalid month. Changes cancelled.\n");
    return;
  }

  bills[index].units = readFloat("Enter New Units: ");

  calculate(&bills[index]);

  if (saveBills()) {
    printf("\nCustomer updated successfully.\n");
    displayBill(bills[index]);
  } else {
    bills[index] = old;
    printf("\nUpdate failed. Old record restored.\n");
  }
}

/* Saves payment transaction details */
void logTransaction(Customer c, char method[], char txnID[]) {
  FILE* fp = fopen(TRANSACTION_FILE, "a");

  if (fp == NULL) {
    printf("\nWarning: Transaction history could not be saved.\n");
    return;
  }

  char paymentDate[DATE_SIZE];
  getCurrentDate(paymentDate);

  fprintf(fp,
          "Transaction ID: %s | Customer ID: %d | Name: %s | "
          "Amount: %.2f | Method: %s | Date: %s\n",
          txnID, c.id, c.name, c.total, method, paymentDate);

  fclose(fp);
}

/* Handles online payment */
void onlinePayment(int index) {
  int choice;

  if (strcmp(bills[index].paymentStatus, "Paid") == 0) {
    printf("\nThis bill has already been paid.\n");
    return;
  }

  printf("\n========== ONLINE PAYMENT ==========\n");
  printf("Customer Name : %s\n", bills[index].name);
  printf("Amount        : Rs. %.2f\n", bills[index].total);
  printf("Due Date      : %s\n", bills[index].dueDate);

  printf("\nSelect Payment Method:\n");
  printf("1. UPI\n");
  printf("2. Debit Card\n");
  printf("3. Credit Card\n");

  choice = readInt("\nEnter your choice: ");

  char method[30];
  char detail[100];

  switch (choice) {
    case 1:
      strcpy(method, "UPI");

      printf("Enter UPI ID: ");
      readLine(detail, sizeof(detail));

      if (strchr(detail, '@') == NULL || strlen(detail) < 5 ||
          strchr(detail, '|') != NULL) {
        printf("\nInvalid UPI ID.\n");
        return;
      }
      break;

    case 2:
      strcpy(method, "Debit Card");

      printf("Enter last 4 digits of card: ");
      readLine(detail, sizeof(detail));

      if (strlen(detail) != 4 || strspn(detail, "0123456789") != 4) {
        printf("\nInvalid card digits.\n");
        return;
      }
      break;

    case 3:
      strcpy(method, "Credit Card");

      printf("Enter last 4 digits of card: ");
      readLine(detail, sizeof(detail));

      if (strlen(detail) != 4 || strspn(detail, "0123456789") != 4) {
        printf("\nInvalid card digits.\n");
        return;
      }
      break;

    default:
      printf("\nInvalid payment method.\n");
      return;
  }

  printf("\nProcessing simulated payment...\n");

  char txnID[40];
  time_t now = time(NULL);

  snprintf(txnID, sizeof(txnID), "TXN%ld%03d", (long)now, transactionCounter++);

  Customer old = bills[index];

  strcpy(bills[index].paymentStatus, "Paid");

  if (!saveBills()) {
    bills[index] = old;
    printf("\nPayment record could not be saved.\n");
    return;
  }

  logTransaction(bills[index], method, txnID);

  printf("\nPayment Successful!\n");

  printf("\n========================================\n");
  printf("          PAYMENT RECEIPT\n");
  printf("========================================\n");
  printf("Transaction ID : %s\n", txnID);
  printf("Customer ID    : %d\n", bills[index].id);
  printf("Customer Name  : %s\n", bills[index].name);
  printf("Payment Method : %s\n", method);
  printf("Amount Paid    : Rs. %.2f\n", bills[index].total);
  printf("Payment Status : Paid\n");
  printf("========================================\n");
}

/* Handles cash payment */
void cashPayment(int index) {
  if (strcmp(bills[index].paymentStatus, "Paid") == 0) {
    printf("\nThis bill has already been paid.\n");
    return;
  }

  char confirm[10];

  printf("\nCash Amount: Rs. %.2f\n", bills[index].total);
  printf("Confirm cash received? (Y/N): ");
  readLine(confirm, sizeof(confirm));

  if (strcmp(confirm, "Y") != 0 && strcmp(confirm, "y") != 0) {
    printf("\nPayment cancelled.\n");
    return;
  }

  Customer old = bills[index];

  strcpy(bills[index].paymentStatus, "Paid");

  if (!saveBills()) {
    bills[index] = old;
    printf("\nCould not save payment status.\n");
    return;
  }

  char txnID[40];
  time_t now = time(NULL);

  snprintf(txnID, sizeof(txnID), "CASH%ld%03d", (long)now,
           transactionCounter++);

  logTransaction(bills[index], "Cash", txnID);

  printf("\nCash payment recorded successfully!\n");
  printf("Transaction ID: %s\n", txnID);
}

/* Displays payment options */
void paymentMenu(void) {
  int id = readInt("\nEnter Customer ID: ");
  int index = findIndex(id);

  if (index == -1) {
    printf("\nCustomer not found.\n");
    return;
  }

  displayBill(bills[index]);

  printf("\n========== PAYMENT MANAGEMENT ==========\n");
  printf("1. Pay Bill Online\n");
  printf("2. Pay Bill by Cash\n");
  printf("3. Check Payment Status\n");
  printf("4. Back to Main Menu\n");

  int choice = readInt("\nEnter your choice: ");

  switch (choice) {
    case 1:
      onlinePayment(index);
      break;

    case 2:
      cashPayment(index);
      break;

    case 3: {
      char status[20];

      getPaymentStatus(bills[index], status);

      printf("\nCurrent Payment Status: %s\n", status);
      break;
    }

    case 4:
      return;

    default:
      printf("\nInvalid choice.\n");
  }
}

void generateReceipt(int index) {
  char filename[60];
  char status[20];

  snprintf(filename, sizeof(filename), "receipt_%d.txt", bills[index].id);

  FILE* fp = fopen(filename, "w");

  if (fp == NULL) {
    printf("\nUnable to generate receipt.\n");
    return;
  }

  getPaymentStatus(bills[index], status);

  fprintf(fp, "========================================\n");
  fprintf(fp, "        ELECTRICITY BILL RECEIPT\n");
  fprintf(fp, "========================================\n");
  fprintf(fp, "Customer ID    : %d\n", bills[index].id);
  fprintf(fp, "Customer Name  : %s\n", bills[index].name);
  fprintf(fp, "Billing Month  : %s\n", bills[index].month);
  fprintf(fp, "Units Consumed : %.2f\n", bills[index].units);
  fprintf(fp, "Energy Charges : Rs. %.2f\n", bills[index].energy);
  fprintf(fp, "Fixed Charges  : Rs. %.2f\n", bills[index].fixed);
  fprintf(fp, "Surcharge      : Rs. %.2f\n", bills[index].surcharge);
  fprintf(fp, "Total Amount   : Rs. %.2f\n", bills[index].total);
  fprintf(fp, "Bill Date      : %s\n", bills[index].billDate);
  fprintf(fp, "Due Date       : %s\n", bills[index].dueDate);
  fprintf(fp, "Payment Status : %s\n", status);
  fprintf(fp, "========================================\n");

  fclose(fp);

  printf("\nReceipt generated successfully: %s\n", filename);
}

void sortBills(void) {
  int i, j;

  for (i = 0; i < billCount - 1; i++) {
    for (j = 0; j < billCount - i - 1; j++) {
      if (bills[j].id > bills[j + 1].id) {
        Customer temp = bills[j];
        bills[j] = bills[j + 1];
        bills[j + 1] = temp;
      }
    }
  }

  if (saveBills()) printf("\nRecords sorted by Customer ID.\n");
}

void monthlyAnalytics(void) {
  if (billCount == 0) {
    printf("\nNo records available.\n");
    return;
  }

  char month[MONTH_SIZE];
  int count = 0;
  float total = 0;

  printf("\nEnter Month for Analytics: ");
  readLine(month, MONTH_SIZE);

  int i;

  for (i = 0; i < billCount; i++) {
    if (strcmp(bills[i].month, month) == 0) {
      count++;
      total += bills[i].total;
    }
  }

  printf("\n========== MONTHLY ANALYTICS ==========\n");
  printf("Month             : %s\n", month);
  printf("Total Bills       : %d\n", count);
  printf("Total Bill Amount : Rs. %.2f\n", total);
  printf("=======================================\n");
}

void generateReports(void) {
  FILE* fp = fopen("monthly_report.txt", "w");

  if (fp == NULL) {
    printf("\nUnable to generate report.\n");
    return;
  }

  int i;
  float total = 0;
  int paid = 0, unpaid = 0, overdue = 0;

  

  fprintf(fp, "========== ELECTRICITY BILL REPORT ==========\n");

  for (i = 0; i < billCount; i++) {
    char status[20];

    getPaymentStatus(bills[i], status);

    total += bills[i].total;

    if (strcmp(status, "Paid") == 0)
      paid++;
    else if (strcmp(status, "Overdue") == 0)
      overdue++;
    else
      unpaid++;

    fprintf(fp,
            "ID: %d | Name: %s | Month: %s | Amount: %.2f | "
            
            "Due: %s | Status: %s\n",
            bills[i].id, bills[i].name, bills[i].month, bills[i].total,
            bills[i].dueDate, status);
  }

  fprintf(fp, "\nTotal Customers : %d\n", billCount);
  fprintf(fp, "Total Amount    : Rs. %.2f\n", total);
  fprintf(fp, "Paid Bills      : %d\n", paid);
  fprintf(fp, "Unpaid Bills    : %d\n", unpaid);
  fprintf(fp, "Overdue Bills   : %d\n", overdue);

  fclose(fp);

  printf("\nReport generated successfully: monthly_report.txt\n");
}
