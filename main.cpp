
#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstring>
#include <limits>

using namespace std;

const int MAX_ASSETS = 10;

// Structure for investor details
struct Investor
{
    char name[50];
    char portfolioName[50];
};

// Structure for investment details
struct Asset
{
    char assetName[40];
    double currentValue;
    double targetPercent;
};

// Nested structure with array of structures
struct Portfolio
{
    Investor investor;
    Asset assets[MAX_ASSETS];
    int assetCount;
};

// Input validation for numbers
double getNumber(const char* message,
                 double minimum, double maximum)
{
    double value;

    while (true)
    {
        cout << message;

        if (cin >> value &&
            value >= minimum &&
            value <= maximum)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid input! Try again.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Input validation for text
void getText(const char* message, char* text, int size)
{
    while (true)
    {
        cout << message;
        cin.getline(text, size);

        if (cin.fail())
        {
            cout << "Input too long! Try again.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else if (strlen(text) == 0)
        {
            cout << "Name cannot be empty!\n";
        }
        else
        {
            return;
        }
    }
}

// Portfolio Manager Class
class PortfolioManager
{
private:

    Portfolio portfolio;

    double calculateTotal()
    {
        double total = 0;

        for (int i = 0; i < portfolio.assetCount; i++)
        {
            total += portfolio.assets[i].currentValue;
        }

        return total;
    }

    double calculateTargetTotal()
    {
        double total = 0;

        for (int i = 0; i < portfolio.assetCount; i++)
        {
            total += portfolio.assets[i].targetPercent;
        }

        return total;
    }

public:

    // Constructor
    PortfolioManager()
    {
        portfolio.assetCount = 0;
    }

    // Add investor details
    void addInvestor()
    {
        cout << "\n--- INVESTOR DETAILS ---\n";

        getText("Enter investor name: ",
                portfolio.investor.name, 50);

        getText("Enter portfolio name: ",
                portfolio.investor.portfolioName, 50);

        cout << "\nInvestor details saved successfully!\n";
    }

    // Add investment
    void addAsset()
    {
        if (portfolio.assetCount >= MAX_ASSETS)
        {
            cout << "\nMaximum asset limit reached!\n";
            return;
        }

        Asset &a = portfolio.assets[portfolio.assetCount];

        cout << "\n--- ADD INVESTMENT ---\n";

        getText("Enter asset name: ", a.assetName, 40);

        // Check duplicate asset
        for (int i = 0; i < portfolio.assetCount; i++)
        {
            if (strcmp(portfolio.assets[i].assetName,
                       a.assetName) == 0)
            {
                cout << "Asset already exists!\n";
                return;
            }
        }

        a.currentValue = getNumber(
            "Enter current investment value: ", 0.01, 1000000000);

        a.targetPercent = 0;

        portfolio.assetCount++;

        cout << "\nInvestment added successfully!\n";
    }

    // Display portfolio
    void displayPortfolio()
    {
        if (portfolio.assetCount == 0)
        {
            cout << "\nNo investments available!\n";
            return;
        }

        cout << "\n========== PORTFOLIO DETAILS ==========\n";

        cout << "Investor: " << portfolio.investor.name << endl;
        cout << "Portfolio: " << portfolio.investor.portfolioName << endl;

        cout << "\n";

        cout << left << setw(20) << "Asset"
             << right << setw(18) << "Value"
             << setw(15) << "Target (%)" << endl;

        cout << string(53, '-') << endl;

        for (int i = 0; i < portfolio.assetCount; i++)
        {
            cout << left << setw(20)
                 << portfolio.assets[i].assetName
                 << right << setw(18)
                 << fixed << setprecision(2)
                 << portfolio.assets[i].currentValue
                 << setw(15)
                 << portfolio.assets[i].targetPercent
                 << endl;
        }

        cout << "\nTotal Portfolio Value: Rs. "
             << calculateTotal() << endl;
    }

    // Set target allocation
    void setTargetAllocation()
    {
        if (portfolio.assetCount == 0)
        {
            cout << "\nAdd investments first!\n";
            return;
        }

        cout << "\n--- SET TARGET ALLOCATION ---\n";

        double assigned = 0;

        for (int i = 0; i < portfolio.assetCount; i++)
        {
            cout << "\nAsset: "
                 << portfolio.assets[i].assetName << endl;

            double remaining = 100.0 - assigned;

            portfolio.assets[i].targetPercent =
                getNumber("Enter target percentage: ", 0, remaining);

            assigned += portfolio.assets[i].targetPercent;
        }

        cout << "\nTarget allocation saved.\n";
        cout << "Total assigned: " << assigned << "%\n";
    }

    // Calculate current allocation
    void calculateAllocation()
    {
        double total = calculateTotal();

        if (total <= 0)
        {
            cout << "\nNo investment value available!\n";
            return;
        }

        cout << "\n--- CURRENT ASSET ALLOCATION ---\n";

        for (int i = 0; i < portfolio.assetCount; i++)
        {
            double percentage =
                (portfolio.assets[i].currentValue / total) * 100;

            cout << left << setw(20)
                 << portfolio.assets[i].assetName
                 << fixed << setprecision(2)
                 << percentage << "%\n";
        }

        cout << "\nTotal Allocation: 100%\n";
    }

    // Generate rebalancing advisory
    void generateAdvisory()
    {
        if (portfolio.assetCount == 0)
        {
            cout << "\nNo investments available!\n";
            return;
        }

        double total = calculateTotal();
        double targetTotal = calculateTargetTotal();

        if (fabs(targetTotal - 100.0) > 0.01)
        {
            cout << "\nError: Target allocation must total 100%.\n";
            cout << "Please set target allocation again.\n";
            return;
        }

        cout << "\n======= REBALANCING ADVISORY =======\n";

        cout << "Total Portfolio Value: Rs. "
             << fixed << setprecision(2) << total << endl;

        cout << "\n";

        cout << left << setw(15) << "Asset"
             << right << setw(12) << "Current%"
             << setw(12) << "Target%"
             << setw(18) << "Difference" << endl;

        cout << string(57, '-') << endl;

        for (int i = 0; i < portfolio.assetCount; i++)
        {
            Asset a = portfolio.assets[i];

            double currentPercent =
                (a.currentValue / total) * 100;

            double targetValue =
                (a.targetPercent / 100) * total;

            double difference =
                targetValue - a.currentValue;

            cout << left << setw(15) << a.assetName
                 << right << setw(12) << currentPercent
                 << setw(12) << a.targetPercent
                 << setw(18) << difference << endl;

            if (fabs(difference) < 0.01)
            {
                cout << "  -> Allocation is balanced.\n";
            }
            else if (difference > 0)
            {
                cout << "  -> Hypothetical increase: Rs. "
                     << difference << endl;
            }
            else
            {
                cout << "  -> Hypothetical reduction: Rs. "
                     << fabs(difference) << endl;
            }

            cout << endl;
        }

        cout << "Note: Educational simulation only.\n";
        cout << "No actual transactions are performed.\n";
    }

    // Main menu
    void menu()
    {
        int choice;

        do
        {
            cout << "\n====================================\n";
            cout << " PORTFOLIO REBALANCING ADVISORY\n";
            cout << "====================================\n";

            cout << "1. Add Investor Details\n";
            cout << "2. Add Investment\n";
            cout << "3. Display Portfolio\n";
            cout << "4. Calculate Current Allocation\n";
            cout << "5. Set Target Allocation\n";
            cout << "6. Generate Rebalancing Advisory\n";
            cout << "7. Exit\n";

            cout << "====================================\n";

            choice = (int)getNumber("Enter your choice: ", 1, 7);

            switch (choice)
            {
                case 1:
                    addInvestor();
                    break;

                case 2:
                    addAsset();
                    break;

                case 3:
                    displayPortfolio();
                    break;

                case 4:
                    calculateAllocation();
                    break;

                case 5:
                    setTargetAllocation();
                    break;

                case 6:
                    generateAdvisory();
                    break;

                case 7:
                    cout << "\nThank you for using the system!\n";
                    break;
            }

        } while (choice != 7);
    }
};

// Main function
int main()
{
    PortfolioManager manager;

    cout << "Welcome to Portfolio Rebalancing System!\n";

    manager.menu();

    return 0;
}
