
Customer bills[MAX_BILLS];
int billCount = 0;
int transactionCounter = 1;

/* Function declarations */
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
