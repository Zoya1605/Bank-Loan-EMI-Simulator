# Bank Loan & EMI Eligibility Simulator

A modular financial underwriting and EMI amortization engine built in **C++17 using Object-Oriented Design, STL containers, and File I/O**.

## Key Features

- **Credit & FOIR Underwriting Rules:** Evaluates loan applications against loan-specific credit score thresholds and Fixed Obligation to Income Ratio (`FOIR`) caps (`45%` standard, `55%` for credit scores `>= 750`).
- **Exact EMI & Reverse Borrowing Capacity:** Computes reducing-balance monthly EMIs, total interest payable, and the maximum principal an applicant qualifies for given their existing debt.
- **Month-by-Month Amortization Schedule:** Exports full principal-vs-interest breakdown tables to `reports/<application_id>_amortization.txt`.
- **Batch CSV Processing:** Reads bulk loan applications from `data/loan_applications.csv` and outputs an audited approval summary to `reports/loan_eligibility_summary.csv`.

## Project Structure

```text
Bank-Loan-EMI-Simulator/
├── src/
│   ├── LoanApplication.h       # Data structures for loan inputs & underwriting outputs
│   ├── LoanEngine.h            # Financial engine interface declarations
│   ├── LoanEngine.cpp          # EMI math, FOIR rules, CSV parser & schedule exporter
│   └── main.cpp                # Interactive & batch CLI runner
├── data/
│   └── loan_applications.csv   # Sample multi-applicant dataset
├── reports/
│   └── loan_eligibility_summary.csv # Pre-generated batch underwriting report
└── README.md                   # Project documentation
```

## How to Compile & Run

1. **Compile with g++ (C++17):**
   ```bash
   cd Bank-Loan-EMI-Simulator
   g++ -std=c++17 -O2 src/main.cpp src/LoanEngine.cpp -o loan_simulator
   ```

2. **Run the executable:**
   ```bash
   ./loan_simulator
   ```
