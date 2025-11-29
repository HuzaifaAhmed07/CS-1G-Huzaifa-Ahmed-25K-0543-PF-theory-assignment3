#include <stdio.h>

float calculateRepayment(float loan, float interestRate, int years, float installment, int year) {
    
    if (loan <= 0 || years == 0) {
        printf("Loan fully repaid or no years remaining.\n");
        return 0;
    }

    
    loan = loan + (loan * interestRate);


    float paidThisYear;
    if (loan >= installment)
        paidThisYear = installment;
    else
        paidThisYear = loan;  // last payment

    loan -= paidThisYear;

    printf("Year %d: Remaining loan = %.2f\n", year, loan);

    
    return paidThisYear + calculateRepayment(loan, interestRate, years - 1, installment, year + 1);
}

int main() {
    float loan = 100000;
    float rate = 0.05;       
    int years = 3;
    float installment = 40000;

    printf("Repayment Schedule:\n");

    float total = calculateRepayment(loan, rate, years, installment, 1);

    printf("\nTotal Amount Paid in %d years = %.2f\n", years, total);

    return 0;
}
