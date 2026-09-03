/*
 * Lab 6: Implementation of problems using functions.
*/

#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>

/*
 FUNCTION DEFINITION:
 computeTaxDeduction() is a user-defined function that returns a calculated value
*/
// Function for isolated tax calculation
double computeTaxDeduction(double amount) {
    return amount * 0.015;
}

/*
 FUNCTION DEFINITION:
 executeDirectLedgerAudit() is a user-defined void function
*/
// Function using pointer to establish a direct link to update account balance
void executeDirectLedgerAudit(double *mainBalanceFile, double changeAmount) {
    *mainBalanceFile += changeAmount;
}

/*
 FUNCTION DEFINITION:
 runInvestmentProjection() is a user-defined function that returns a calculated value
*/
// Function for isolated wealth simulation projection calculations
double runInvestmentProjection(double currentAsset, double rate) {
    return currentAsset * (1.0 + rate);
}

int main() {
    double accountBalance = 15000.00;
    int accountNo, choice, txCounter = 0;
    bool isSystemOnline = true;

    int targetYear;
    int i, j;
    int limit;

    double txHistory[50] = {0.0}; 
    double budgetCategories[5] = {0.0};

    // Branch vault matrix to track regional cash reserves
    double branchVaultMatrix[3][2] = {
        {50000.00, 25000.00},
        {45000.00, 30000.00},
        {60000.00, 15000.00}
    };

    // Underwriting matrix to log historical applicant criteria 
    int loanLogMatrix[3][2] = {
        {25, 720},
        {42, 610},
        {55, 820}
    };

    // Stating with Banner
    printf("=================================================================\n");
    printf("       INTEGRATED BANKING & FINANCIAL MANAGEMENT TERMINAL        \n");
    printf("=================================================================\n");

    // Customer profile management for alphanumeric verification
    char registeredProfileName[30] = "Admin";
    char inputProfileName[30];
    char profileStatusTag[50] = "ACTIVE_ID_";
    
    printf("[PROFILE MANAGEMENT] Enter Alphanumeric User Name: ");
    scanf("%s", inputProfileName);

    // Account Authentication
    bool accessGranted = false;
    do {
        printf("\n[AUTHENTICATION] Enter 4-Digit Account Number: ");
        scanf("%d", &accountNo);

        // Account must be a 4-digit number and a multiple of 7
        if (accountNo % 7 == 0 && accountNo >= 1000 && accountNo <= 9999 && strcmp(inputProfileName, registeredProfileName) == 0) {
            printf(">> ACCESS GRANTED: Security Token Verified.\n");
            accessGranted = true;
            
            // String manipulation tool to combine string metadata dynamically
            strcat(profileStatusTag, inputProfileName);
            printf(">> Profile System Security Key Generated: %s\n", profileStatusTag);
        } else {
            printf(">> ACCESS DENIED: Invalid Credentials. Retry.\n");
            printf("[RE-AUTHENTICATION] Enter Alphanumeric User Name: ");
            scanf("%s", inputProfileName);
        }
    } while (!accessGranted);

    printf("=================================================================\n");

    // Main Menu
    while (isSystemOnline) {
        printf("\n--- MAIN OPERATIONS MENU ---\n");
        printf("1. Retail Ledger (Deposits & Withdrawals)\n");
        printf("2. Credit Underwriting (Loan Risk Evaluation)\n");
        printf("3. Wealth Management (Investment Growth Simulation)\n");
        printf("4. Categorized Budget Tracker (Expense Management)\n");
        printf("5. Transaction History (Mini-Statement Log)\n");
        printf("6. Regional Cash Grid Vault\n");
        printf("7. Underwriting Risk Log Grid\n");
        printf("8. Exit Terminal\n");
        printf("Select Option (1-8): ");
        scanf("%d", &choice);

        switch (choice) {

            // Retail Ledger
            case 1: {
                char transactionType;
                double processAmount;

                printf("\n>>> RETAIL VAULT LEDGER <<<\n");
                printf("Current Liquidity: $%.2f\n", accountBalance);
                printf("Transaction Type (D = Deposit, W = Withdrawal): ");
                scanf(" %c", &transactionType);
                printf("Enter Amount ($): ");
                scanf("%lf", &processAmount);

                if (processAmount <= 0.0) {
                    printf("Error: Transaction volume must be positive.\n");
                } 
                else if (transactionType == 'D' || transactionType == 'd') {
                    /*
                     FUNCTION CALL:
                     computeTaxDeduction() is called to calculate the deposit tax
                    */
                    double tax = computeTaxDeduction(processAmount);
                    double finalDeposit = processAmount - tax;
                    
                    /*
                     FUNCTION CALL:
                     executeDirectLedgerAudit() is called to update the balance after a deposit
                    */
                    executeDirectLedgerAudit(&accountBalance, finalDeposit);
                    
                    // Modulo keeps index between 0 and 49 so it never overflows the array
                    txHistory[txCounter % 50] = finalDeposit;
                    txCounter++;
                    printf("Isolated Fiscal Tax Deducted: $%.2f\n", tax);
                    printf("Success: Balance updated to $%.2f\n", accountBalance);
                } 
                else if (transactionType == 'W' || transactionType == 'w') {
                    if (processAmount > accountBalance) {
                        printf("Rejected: Insufficient asset reserves.\n");
                    } else {
                        /*
                         FUNCTION CALL:
                         executeDirectLedgerAudit() is called to update the balance after a withdrawal
                        */
                        executeDirectLedgerAudit(&accountBalance, -processAmount);
                        
                        // Modulo keeps index between 0 and 49 so it never overflows the array
                        txHistory[txCounter % 50] = -processAmount;
                        txCounter++;
                        printf("Success: Cash dispersed. Balance: $%.2f\n", accountBalance);

                        // Charge a $50 fee if the balance drops below $2000
                        double lowBalancePenalty = (accountBalance < 2000.0) ? 50.00 : 0.00;
                        if (lowBalancePenalty > 0.0) {
                            /*
                             FUNCTION CALL:
                             executeDirectLedgerAudit() is called to deduct the low-balance penalty fee
                            */
                            executeDirectLedgerAudit(&accountBalance, -lowBalancePenalty);
                            printf("Notice: Minimum limit broken. Deducted $%.2f fee.\n", lowBalancePenalty);
                            printf("Corrected Balance: $%.2f\n", accountBalance);
                        }
                    }
                } 
                else {
                    printf("Error: Unrecognized transaction code.\n");
                }
                break;
            }

            // Credit Underwriting
            case 2: {
                int userAge, creditScore, pastDefaults;
                double activeDebt, grossMonthlySalary;

                printf("\n>>> CREDIT UNDERWRITING ENGINE <<<\n");
                printf("Enter Applicant Age: ");
                scanf("%d", &userAge);
                printf("Enter Credit Score (300 - 850): ");
                scanf("%d", &creditScore);
                printf("Enter Total Monthly Debt Outflows ($): ");
                scanf("%lf", &activeDebt);
                printf("Enter Gross Monthly Salary ($): ");
                scanf("%lf", &grossMonthlySalary);
                printf("Has defaulted on loans in past 2 years? (1=Yes, 0=No): ");
                scanf("%d", &pastDefaults);

                double debtToIncomeRatio = (activeDebt / grossMonthlySalary) * 100.0;

                // Core rule: Approve if age 21-65, no defaults, and debt < 45% OR if credit score is exceptional
                bool isLoanApproved = (!pastDefaults && userAge >= 21 && userAge <= 65 && debtToIncomeRatio < 45.0) || (creditScore > 810);

                printf("\n--- Risk Summary ---\n");
                printf("Calculated Debt-To-Income Ratio: %.2f%%\n", debtToIncomeRatio);

                if (isLoanApproved) {
                    printf("Verdict: APPLICATION AUTOMATICALLY APPROVED.\n");
                } else if (creditScore >= 650 && debtToIncomeRatio <= 50.0) {
                    printf("Verdict: ESCALATED TO HUMAN UNDERWRITER FOR REVIEW.\n");
                } else {
                    printf("Verdict: APPLICATION REJECTED (High Risk Profile).\n");
                }
                break;
            }

            // Wealth Management
            case 3: {
                double setupInvestment, flatYieldRate;
                int trackingHorizonYears;

                printf("\n>>> WEALTH MANAGEMENT SCHEDULER <<<\n");
                printf("Enter Seed Investment ($): ");
                scanf("%lf", &setupInvestment);
                printf("Enter Expected Annual Yield Rate (%%): ");
                scanf("%lf", &flatYieldRate);
                printf("Enter Timeline (Years): ");
                scanf("%d", &trackingHorizonYears);

                double rateFactor = flatYieldRate / 100.0;

                printf("\nYear \t| Projected Account Value \t\t| Special Fiscal Notation\n");
                printf("-----------------------------------------------------------------\n");

                for (targetYear = 1; targetYear <= trackingHorizonYears; targetYear++) {
                    // Function called to handle dynamic math simulation tracking safely
                    /*
                     FUNCTION CALL:
                     runInvestmentProjection() is called each year to grow the investment
                    */
                    setupInvestment = runInvestmentProjection(setupInvestment, rateFactor);

                    // Every 5th year skips the $25 maintenance fee
                    if (targetYear % 5 == 0) {
                        printf("%d \t| $%-30.2f \t| [TAX HOLIDAY] Automated Fee Omission\n", targetYear, setupInvestment);
                        continue;
                    }

                    setupInvestment -= 25.00; 

                    // Stop simulating if investment hits or passes 1 million
                    if (setupInvestment >= 1000000.00) {
                        printf("%d \t| $%-30.2f \t| [CIRCUIT BREAKER] Hard Asset Ceiling Burst\n", targetYear, setupInvestment);
                        break;
                    }

                    printf("%d \t| $%-30.2f \t| Standard Ledger Step\n", targetYear, setupInvestment);
                }
                break;
            }

            // Categorized Budget Tracker
            case 4: {
                int categoryChoice;
                double expenseAmount;

                printf("\n>>> CATEGORIZED BUDGET TRACKER <<<\n");
                
                while (true) {
                    printf("\n0. Save & Exit to Main Menu\n1. Food/Groceries\n2. Utilities/Bills\n3. Rent/Mortgage\n4. Entertainment\n5. Miscellaneous\n");
                    printf("Select Option: ");
                    scanf("%d", &categoryChoice);

                    if (categoryChoice == 0) {
                        printf("Exiting tracker and returning to dashboard.\n");
                        break;
                    }

                    printf("Enter Expense Amount ($): ");
                    scanf("%lf", &expenseAmount);

                    if (expenseAmount <= 0.0 || expenseAmount > accountBalance) {
                        printf("Error: Invalid amount or exceeds available balance.\n");
                    } else {
                        /*
                         FUNCTION CALL:
                         executeDirectLedgerAudit() is called to deduct a tracked expense
                        */
                        executeDirectLedgerAudit(&accountBalance, -expenseAmount);
                        
                        // Modulo keeps index between 0 and 49 so it never overflows the array
                        txHistory[txCounter % 50] = -expenseAmount;
                        txCounter++;

                        if (categoryChoice == 1) budgetCategories[0] += expenseAmount;
                        else if (categoryChoice == 2) budgetCategories[1] += expenseAmount;
                        else if (categoryChoice == 3) budgetCategories[2] += expenseAmount;
                        else if (categoryChoice == 4) budgetCategories[3] += expenseAmount;
                        else if (categoryChoice == 5) budgetCategories[4] += expenseAmount;
                        else printf("Warning: Unrecognized Category.\n");

                        printf("Success: Expense recorded. Current Balance: $%.2f\n", accountBalance);
                    }
                }

                printf("\n--- Current Spending Breakdown ---\n");
                printf("Food: $%.2f | Bills: $%.2f | Rent: $%.2f | Entertainment: $%.2f | Misc: $%.2f\n", 
                       budgetCategories[0], budgetCategories[1], budgetCategories[2], budgetCategories[3], budgetCategories[4]);
                break;
            }

            // Transaction History
            case 5: {
                printf("\n>>> TRANSACTION HISTORY MINI-STATEMENT <<<\n");
                if (txCounter == 0) {
                    printf("No recorded transactions found for this session.\n");
                } else {
                    // Caps history printing at 50 to prevent array index bounds errors
                    limit = (txCounter > 50) ? 50 : txCounter;
                    printf("Displaying last %d operations:\n", limit);
                    printf("ID \t| Type       \t\t| Amount\n");
                    printf("-----------------------------------------\n");
                    
                    for (i = 0; i < limit; i++) {
                        if (txHistory[i] > 0) {
                            printf("#%d \t| DEPOSIT    \t\t| +$%.2f\n", i + 1, txHistory[i]);
                        } else {
                            printf("#%d \t| WITHDRAWAL \t\t| -$%.2f\n", i + 1, -txHistory[i]);
                        }
                    }
                }
                printf("-----------------------------------------\n");
                printf("CURRENT ACCOUNT BALANCE \t| $%.2f\n", accountBalance);
                break;
            }

            // Grid Layout calculations for regional reserves
            case 6: {
                double columnTotals[2] = {0.0, 0.0};
                printf("\n>>> REGIONAL CASH BRANCH VAULT MATRIX <<<\n");
                printf("Branch ID \t| Liquid Vault \t\t| Reserve Vault \t| Row Total\n");
                printf("----------------------------------------------------------------------------------\n");
                
                for(i = 0; i < 3; i++) {
                    double rowTotal = 0.0;
                    printf("Branch #%d \t| ", i + 1);
                    for(j = 0; j < 2; j++) {
                        printf("$%-12.2f \t| ", branchVaultMatrix[i][j]);
                        rowTotal += branchVaultMatrix[i][j];
                        columnTotals[j] += branchVaultMatrix[i][j];
                    }
                    printf("$%.2f\n", rowTotal);
                }
                printf("----------------------------------------------------------------------------------\n");
                printf("COL TOTALS \t| $%-12.2f \t| $%-12.2f\n", columnTotals[0], columnTotals[1]);
                break;
            }

            // Grid layout calculations for underwriting criteria history logs
            case 7: {
                int scoreSum = 0;
                printf("\n>>> CREDIT UNDERWRITING APPLICATION MATRIX LOG <<<\n");
                printf("App ID \t\t| Applicant Age \t| Logged Credit Score\n");
                printf("-----------------------------------------------------------------\n");
                
                for(i = 0; i < 3; i++) {
                    printf("Log #%d \t\t| ", i + 1);
                    printf("%-15d \t| ", loanLogMatrix[i][0]);
                    printf("%d\n", loanLogMatrix[i][1]);
                    scoreSum += loanLogMatrix[i][1];
                }
                printf("-----------------------------------------------------------------\n");
                printf("Average Logged Credit Bureau Score: %d\n", scoreSum / 3);
                break;
            }

            // Exit
            case 8:
                printf("\nShutting down secure mainframe terminals. Goodbye!\n");
                isSystemOnline = false; 
                break;

            default:
                printf("\nAlert: Unrecognized tracking command string. Retry.\n");
        }
        printf("\n=================================================================\n");
    }

    return 0;
}

