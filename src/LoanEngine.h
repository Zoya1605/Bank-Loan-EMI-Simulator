#ifndef LOAN_ENGINE_H
#define LOAN_ENGINE_H

#include "LoanApplication.h"
#include <string>
#include <vector>

class LoanEngine {
public:
    static double calculateEmi(double principal, double annualRatePercent, int tenureMonths);
    static double calculateMaxPrincipalFromEmi(double allowedEmi, double annualRatePercent, int tenureMonths);
    static EligibilityResult evaluate(const LoanApplication& app);
    static std::vector<LoanApplication> loadApplicationsFromCsv(const std::string& filePath);
    static void exportSummaryCsv(
        const std::string& filePath,
        const std::vector<LoanApplication>& apps,
        const std::vector<EligibilityResult>& results
    );
    static void exportAmortizationSchedule(
        const std::string& filePath,
        const LoanApplication& app,
        const EligibilityResult& res
    );
};

#endif // LOAN_ENGINE_H
