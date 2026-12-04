#ifndef LOAN_APPLICATION_H
#define LOAN_APPLICATION_H

#include <string>

struct LoanApplication {
    std::string applicationId;
    std::string applicantName;
    std::string loanType;       // Home, Education, Personal, Auto
    double monthlyIncome;
    double existingEmi;
    int creditScore;
    double requestedAmount;
    double annualInterestRate;
    int tenureMonths;
};

struct EligibilityResult {
    bool approved;
    std::string decisionReason;
    double maxEligibleAmount;
    double monthlyEmi;
    double totalInterestPayable;
    double totalAmountPayable;
    double postLoanFoirPercent; // Fixed Obligation to Income Ratio
};

#endif // LOAN_APPLICATION_H
