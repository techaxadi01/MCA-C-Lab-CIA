/*
 * Lab 3: Implementation of Decision Making, Branching and Looping.
*/

#include <stdio.h>
#include <stdbool.h>
#include <math.h>

int main() {
    double accountBalance = 15000.00;
    int accountNo, choice, txCounter = 0;
    bool isSystemOnline = true;

    int targetYear;
    int i;
    int limit;

    double txHistory[50] = {0.0}; 
    double budgetCategories[5] = {0.0};

    // Stating with Banner
    printf("=================================================================\n");
    printf("       INTEGRATED BANKING & FINANCIAL MANAGEMENT TERMINAL        \n");
    printf("=================================================================\n");

    // Account Authentitication
    bool accessGranted = false;
    /*
     LOOPING:
     do-while loop repeats the authentication prompt until access is granted
    */
    do {
        printf("\n[AUTHENTICATION] Enter 4-Digit Account Number: ");
        scanf("%d", &accountNo);

        // Account must be a 4-digit number and a multiple of 7
        /*
         DECISION MAKING:
         if condition validates the entered account number
        */
        if (accountNo % 7 == 0 && accountNo >= 1000 && accountNo <= 9999) {
            printf(">> ACCESS GRANTED: Security Token Verified.\n");
            accessGranted = true;
        /*
         BRANCHING:
         else runs when the account number check fails
        */
        } else {
            printf(">> ACCESS DENIED: Invalid Account Check-Digit. Retry.\n");
        }
    } while (!accessGranted);

    printf("=================================================================\n");

    // Main Menu
    /*
     LOOPING:
     while loop keeps the main menu running until the system is shut down
    */
    while (isSystemOnline) {
        printf("\n--- MAIN OPERATIONS MENU ---\n");
        printf("1. Retail Ledger (Deposits & Withdrawals)\n");
        printf("2. Credit Underwriting (Loan Risk Evaluation)\n");
        printf("3. Wealth Management (Investment Growth Simulation)\n");
        printf("4. Categorized Budget Tracker (Expense Management)\n");
        printf("5. Transaction History (Mini-Statement Log)\n");
        printf("6. Exit Terminal\n");
        printf("Select Option (1-6): ");
        scanf("%d", &choice);

        /*
         BRANCHING:
         switch-case selects which banking operation to run based on user choice
        */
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

                /*
                 DECISION MAKING:
                 if checks that the transaction amount is positive
                */
                if (processAmount <= 0.0) {
                    printf("Error: Transaction volume must be positive.\n");
                } 
                /*
                 BRANCHING:
                 else if routes to the deposit logic
                */
                else if (transactionType == 'D' || transactionType == 'd') {
                    accountBalance += processAmount;
                    // Modulo keeps index between 0 and 49 so it never overflows the array
                    txHistory[txCounter % 50] = processAmount;
                    txCounter++;
                    printf("Success: Balance updated to $%.2f\n", accountBalance);
                } 
                /*
                 BRANCHING:
                 else if routes to the withdrawal logic
                */
                else if (transactionType == 'W' || transactionType == 'w') {
                    if (processAmount > accountBalance) {
                        printf("Rejected: Insufficient asset reserves.\n");
                    } else {
                        accountBalance -= processAmount;
                        // Modulo keeps index between 0 and 49 so it never overflows the array
                        txHistory[txCounter % 50] = -processAmount;
                        txCounter++;
                        printf("Success: Cash dispersed. Balance: $%.2f\n", accountBalance);

                        // Charge a $50 fee if the balance drops below $2000
                        double lowBalancePenalty = (accountBalance < 2000.0) ? 50.00 : 0.00;
                        if (lowBalancePenalty > 0.0) {
                            accountBalance -= lowBalancePenalty;
                            printf("Notice: Minimum limit broken. Deducted $%.2f fee.\n", lowBalancePenalty);
                            printf("Corrected Balance: $%.2f\n", accountBalance);
                        }
                    }
                } 
                /*
                 BRANCHING:
                 else handles an unrecognized transaction code
                */
                else {
                    printf("Error: Unrecognized transaction code.\n");
                }
                /*
                 BRANCHING:
                 break exits this case of the switch
                */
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

                /*
                 DECISION MAKING:
                 if-else if-else decides the loan verdict
                */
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

                printf("\nYear \t| Projected Account Value \t| Special Fiscal Notation\n");
                printf("-----------------------------------------------------------------\n");

                /*
                 LOOPING:
                 for loop simulates investment growth year by year
                */
                for (targetYear = 1; targetYear <= trackingHorizonYears; targetYear++) {
                    setupInvestment = setupInvestment * (1.0 + rateFactor);

                    // Every 5th year skips the $25 maintenance fee
                    /*
                     DECISION MAKING:
                     if checks for a tax holiday year
                    */
                    if (targetYear % 5 == 0) {
                        printf("%d \t| $%-30.2f \t| [TAX HOLIDAY] Automated Fee Omission\n", targetYear, setupInvestment);
                        /*
                         BRANCHING:
                         continue skips the rest of this loop iteration
                        */
                        continue;
                    }

                    setupInvestment -= 25.00; 

                    // Stop simulating if investment hits or passes 1 million
                    /*
                     DECISION MAKING:
                     if checks whether the investment ceiling is reached
                    */
                    if (setupInvestment >= 1000000.00) {
                        printf("%d \t| $%-30.2f \t| [CIRCUIT BREAKER] Hard Asset Ceiling Burst\n", targetYear, setupInvestment);
                        /*
                         BRANCHING:
                         break exits the for loop early
                        */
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
                
                /*
                 LOOPING:
                 while(true) repeats the budget tracker submenu until the user exits
                */
                while (true) {
                    printf("\n0. Save & Exit to Main Menu\n1. Food/Groceries\n2. Utilities/Bills\n3. Rent/Mortgage\n4. Entertainment\n5. Miscellaneous\n");
                    printf("Select Option: ");
                    scanf("%d", &categoryChoice);

                    /*
                     DECISION MAKING:
                     if checks whether the user chose to exit the tracker
                    */
                    if (categoryChoice == 0) {
                        printf("Exiting tracker and returning to dashboard.\n");
                        /*
                         BRANCHING:
                         break exits the while(true) submenu loop
                        */
                        break;
                    }

                    printf("Enter Expense Amount ($): ");
                    scanf("%lf", &expenseAmount);

                    if (expenseAmount <= 0.0 || expenseAmount > accountBalance) {
                        printf("Error: Invalid amount or exceeds available balance.\n");
                    } else {
                        accountBalance -= expenseAmount;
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
                    
                    /*
                     LOOPING:
                     for loop walks through the transaction history array
                    */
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

            // Exit
            case 6:
                printf("\nShutting down secure mainframe terminals. Goodbye!\n");
                isSystemOnline = false; 
                break;

            /*
             BRANCHING:
             default handles any unrecognized menu choice
            */
            default:
                printf("\nAlert: Unrecognized tracking command string. Retry.\n");
        }
        printf("\n=================================================================\n");
    }

    return 0;
}