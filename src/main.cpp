#include "LoanEngine.h"
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

void printResultCard(const LoanApplication& app, const EligibilityResult& res) {
    std::cout << "\n------------------------------------------------------------\n";
    std::cout << "Application ID      : " << app.applicationId << " | Applicant: " << app.applicantName << "\n";
    std::cout << "Loan Type & Tenure  : " << app.loanType << " Loan (" << app.tenureMonths << " months @ "
              << std::fixed << std::setprecision(2) << app.annualInterestRate << "% p.a.)\n";
    std::cout << "Requested Principal : INR " << app.requestedAmount << "\n";
    std::cout << "Monthly EMI         : INR " << res.monthlyEmi << "\n";
    std::cout << "Total Interest      : INR " << res.totalInterestPayable << "\n";
    std::cout << "Post-Loan FOIR      : " << res.postLoanFoirPercent << "%\n";
    std::cout << "Max Eligible Loan   : INR " << res.maxEligibleAmount << "\n";
    std::cout << "Decision            : " << res.decisionReason << "\n";
    std::cout << "------------------------------------------------------------\n";
}

void runInteractiveSimulation() {
    LoanApplication app;
    std::cout << "Application ID (e.g., LN-2026-09): ";
    std::getline(std::cin, app.applicationId);
    std::cout << "Applicant Full Name: ";
    std::getline(std::cin, app.applicantName);
    std::cout << "Loan Type (Home / Education / Personal / Auto): ";
    std::getline(std::cin, app.loanType);

    std::cout << "Monthly Net Income (INR): ";
    std::cin >> app.monthlyIncome;
    std::cout << "Existing Monthly EMIs (INR, 0 if none): ";
    std::cin >> app.existingEmi;
    std::cout << "Credit Score (300-900): ";
    std::cin >> app.creditScore;
    std::cout << "Requested Loan Amount (INR): ";
    std::cin >> app.requestedAmount;
    std::cout << "Annual Interest Rate (%): ";
    std::cin >> app.annualInterestRate;
    std::cout << "Tenure (in months, e.g., 60): ";
    std::cin >> app.tenureMonths;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    EligibilityResult res = LoanEngine::evaluate(app);
    printResultCard(app, res);

    std::string schedulePath = "reports/" + app.applicationId + "_amortization.txt";
    LoanEngine::exportAmortizationSchedule(schedulePath, app, res);
    std::cout << "Exported month-by-month amortization schedule to: " << schedulePath << "\n";
}

void runBatchCsvEvaluation() {
    const std::string inputCsv = "data/loan_applications.csv";
    const std::string outputCsv = "reports/loan_eligibility_summary.csv";

    std::vector<LoanApplication> apps = LoanEngine::loadApplicationsFromCsv(inputCsv);
    std::vector<EligibilityResult> results;
    results.reserve(apps.size());

    int approvedCount = 0;
    for (const auto& app : apps) {
        EligibilityResult res = LoanEngine::evaluate(app);
        if (res.approved) approvedCount++;
        results.push_back(res);
        printResultCard(app, res);
    }

    LoanEngine::exportSummaryCsv(outputCsv, apps, results);
    std::cout << "\nBatch Processing Complete: " << approvedCount << " / " << apps.size()
              << " applications approved.\n";
    std::cout << "Exported batch decision report to: " << outputCsv << "\n";
}

int main() {
    std::cout << "============================================================\n";
    std::cout << "       BANK LOAN & EMI ELIGIBILITY SIMULATOR (C++17)        \n";
    std::cout << "============================================================\n";

    while (true) {
        std::cout << "\n1. Evaluate Single Loan Application & Generate Amortization Schedule\n";
        std::cout << "2. Batch-Evaluate Applications from CSV (data/loan_applications.csv)\n";
        std::cout << "0. Exit\n";
        std::cout << "Select option: ";

        std::string choice;
        std::getline(std::cin, choice);

        try {
            if (choice == "1") {
                runInteractiveSimulation();
            } else if (choice == "2") {
                runBatchCsvEvaluation();
            } else if (choice == "0") {
                std::cout << "Exiting simulator.\n";
                break;
            } else {
                std::cout << "Invalid choice. Enter 0, 1, or 2.\n";
            }
        } catch (const std::exception& ex) {
            std::cerr << "[Error] " << ex.what() << "\n";
        }
    }
    return 0;
}
