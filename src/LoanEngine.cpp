#include "LoanEngine.h"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

double LoanEngine::calculateEmi(double principal, double annualRatePercent, int tenureMonths) {
    if (principal <= 0.0 || tenureMonths <= 0) return 0.0;
    if (annualRatePercent <= 0.0) return principal / tenureMonths;

    double monthlyRate = (annualRatePercent / 12.0) / 100.0;
    double factor = std::pow(1.0 + monthlyRate, tenureMonths);
    return (principal * monthlyRate * factor) / (factor - 1.0);
}

double LoanEngine::calculateMaxPrincipalFromEmi(double allowedEmi, double annualRatePercent, int tenureMonths) {
    if (allowedEmi <= 0.0 || tenureMonths <= 0) return 0.0;
    if (annualRatePercent <= 0.0) return allowedEmi * tenureMonths;

    double monthlyRate = (annualRatePercent / 12.0) / 100.0;
    double factor = std::pow(1.0 + monthlyRate, tenureMonths);
    return (allowedEmi * (factor - 1.0)) / (monthlyRate * factor);
}

EligibilityResult LoanEngine::evaluate(const LoanApplication& app) {
    EligibilityResult res{};
    res.monthlyEmi = calculateEmi(app.requestedAmount, app.annualInterestRate, app.tenureMonths);
    res.totalAmountPayable = res.monthlyEmi * app.tenureMonths;
    res.totalInterestPayable = std::max(0.0, res.totalAmountPayable - app.requestedAmount);

    // Minimum credit score policy
    int minCreditScore = 650;
    if (app.loanType == "Personal") minCreditScore = 680;
    else if (app.loanType == "Home") minCreditScore = 660;

    // Maximum Fixed Obligation to Income Ratio (FOIR) cap
    double maxFoirRatio = (app.creditScore >= 750) ? 0.55 : 0.45;
    double maxAllowedTotalEmi = app.monthlyIncome * maxFoirRatio;
    double availableEmiCapacity = std::max(0.0, maxAllowedTotalEmi - app.existingEmi);

    res.maxEligibleAmount = calculateMaxPrincipalFromEmi(
        availableEmiCapacity, app.annualInterestRate, app.tenureMonths
    );
    res.postLoanFoirPercent = (app.monthlyIncome > 0.0)
        ? ((app.existingEmi + res.monthlyEmi) / app.monthlyIncome) * 100.0
        : 100.0;

    if (app.monthlyIncome <= 0.0 || app.requestedAmount <= 0.0 || app.tenureMonths <= 0) {
        res.approved = false;
        res.decisionReason = "REJECTED: Invalid income, principal, or tenure values.";
    } else if (app.creditScore < minCreditScore) {
        res.approved = false;
        res.decisionReason = "REJECTED: Credit score (" + std::to_string(app.creditScore) +
                             ") below minimum threshold (" + std::to_string(minCreditScore) + ").";
    } else if ((app.existingEmi + res.monthlyEmi) > maxAllowedTotalEmi) {
        res.approved = false;
        res.decisionReason = "REJECTED: Debt-to-income FOIR exceeds " +
                             std::to_string(static_cast<int>(maxFoirRatio * 100)) + "% limit.";
    } else {
        res.approved = true;
        res.decisionReason = "APPROVED: Meets credit score and FOIR repayment capacity rules.";
    }

    return res;
}

std::vector<LoanApplication> LoanEngine::loadApplicationsFromCsv(const std::string& filePath) {
    std::vector<LoanApplication> list;
    std::ifstream file(filePath);
    if (!file.is_open()) {
        throw std::runtime_error("Unable to open input CSV file: " + filePath);
    }

    std::string line;
    std::getline(file, line); // skip header
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> cols;
        while (std::getline(ss, token, ',')) {
            cols.push_back(token);
        }
        if (cols.size() < 9) continue;

        LoanApplication app;
        app.applicationId = cols[0];
        app.applicantName = cols[1];
        app.loanType = cols[2];
        app.monthlyIncome = std::stod(cols[3]);
        app.existingEmi = std::stod(cols[4]);
        app.creditScore = std::stoi(cols[5]);
        app.requestedAmount = std::stod(cols[6]);
        app.annualInterestRate = std::stod(cols[7]);
        app.tenureMonths = std::stoi(cols[8]);
        list.push_back(app);
    }
    return list;
}

void LoanEngine::exportSummaryCsv(
    const std::string& filePath,
    const std::vector<LoanApplication>& apps,
    const std::vector<EligibilityResult>& results
) {
    std::ofstream out(filePath);
    if (!out.is_open()) {
        throw std::runtime_error("Unable to write summary CSV: " + filePath);
    }

    out << "application_id,applicant_name,loan_type,credit_score,requested_amount,tenure_months,"
        << "monthly_emi,total_interest,post_loan_foir_pct,max_eligible_amount,status,remarks\n";
    out << std::fixed << std::setprecision(2);

    for (size_t i = 0; i < apps.size() && i < results.size(); ++i) {
        const auto& a = apps[i];
        const auto& r = results[i];
        out << a.applicationId << ","
            << a.applicantName << ","
            << a.loanType << ","
            << a.creditScore << ","
            << a.requestedAmount << ","
            << a.tenureMonths << ","
            << r.monthlyEmi << ","
            << r.totalInterestPayable << ","
            << r.postLoanFoirPercent << ","
            << r.maxEligibleAmount << ","
            << (r.approved ? "APPROVED" : "REJECTED") << ","
            << "\"" << r.decisionReason << "\"\n";
    }
}

void LoanEngine::exportAmortizationSchedule(
    const std::string& filePath,
    const LoanApplication& app,
    const EligibilityResult& res
) {
    std::ofstream out(filePath);
    if (!out.is_open()) {
        throw std::runtime_error("Unable to write amortization schedule: " + filePath);
    }

    out << "=======================================================================\n";
    out << "             LOAN AMORTIZATION & ELIGIBILITY STATEMENT                 \n";
    out << "=======================================================================\n";
    out << std::fixed << std::setprecision(2);
    out << "Application ID   : " << app.applicationId << "\n";
    out << "Applicant Name   : " << app.applicantName << " (" << app.loanType << " Loan)\n";
    out << "Principal Amount : INR " << app.requestedAmount << " @ " << app.annualInterestRate << "% p.a.\n";
    out << "Tenure           : " << app.tenureMonths << " months\n";
    out << "Monthly EMI      : INR " << res.monthlyEmi << "\n";
    out << "Total Interest   : INR " << res.totalInterestPayable << "\n";
    out << "Total Payable    : INR " << res.totalAmountPayable << "\n";
    out << "Status           : " << res.decisionReason << "\n";
    out << "-----------------------------------------------------------------------\n";
    out << std::left << std::setw(8) << "Month"
        << std::right << std::setw(15) << "Opening(INR)"
        << std::setw(14) << "EMI(INR)"
        << std::setw(14) << "Principal"
        << std::setw(14) << "Interest"
        << std::setw(15) << "Closing(INR)" << "\n";
    out << "-----------------------------------------------------------------------\n";

    double balance = app.requestedAmount;
    double monthlyRate = (app.annualInterestRate / 12.0) / 100.0;

    for (int month = 1; month <= app.tenureMonths; ++month) {
        double interestPart = balance * monthlyRate;
        double principalPart = res.monthlyEmi - interestPart;
        if (month == app.tenureMonths || principalPart > balance) {
            principalPart = balance;
        }
        double closingBalance = std::max(0.0, balance - principalPart);

        out << std::left << std::setw(8) << month
            << std::right << std::setw(15) << balance
            << std::setw(14) << (principalPart + interestPart)
            << std::setw(14) << principalPart
            << std::setw(14) << interestPart
            << std::setw(15) << closingBalance << "\n";

        balance = closingBalance;
    }
    out << "=======================================================================\n";
}
