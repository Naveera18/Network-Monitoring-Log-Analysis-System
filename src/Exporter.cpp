#include "../include/Exporter.h"

#include <fstream>
#include <iostream>

using namespace std;

bool Exporter::exportReport(
    const Report& report,
    const string& filename)
{
    ofstream file(filename);

    if (!file.is_open())
    {
        cout << "Error creating report file.\n";
        return false;
    }

    file << "=========================================\n";
    file << "NETWORK MONITORING REPORT\n";
    file << "=========================================\n\n";

    file << "Generated Date:\n";
    file << report.generatedDate << "\n\n";

    file << "========== Activity Summary ==========\n";
    file << report.activitySummary << "\n\n";

    file << "========== Security Findings ==========\n";
    file << report.securityFindings << "\n\n";

    file << "========== Recommendations ==========\n";
    file << report.recommendations << "\n\n";

    file << "========== Alerts ==========\n";

    if (report.alerts.empty())
    {
        file << "No alerts detected.\n";
    }
    else
    {
        for (const auto& alert : report.alerts)
        {
            file << "---------------------------------\n";
            file << "Alert ID    : " << alert.id << "\n";
            file << "Type        : " << alert.type << "\n";
            file << "Severity    : " << alert.severity << "\n";
            file << "Description : " << alert.description << "\n";
            file << "Timestamp   : " << alert.timestamp << "\n";
        }
    }

    file.close();

    cout << "Report exported to " << filename << endl;

    return true;
}

bool Exporter::exportCSV(
          const Report& report,
          const string& filename)
      {
          ofstream file(filename);
      
          if (!file.is_open())
          {
              cout << "Unable to create CSV file.\n";
              return false;
          }
        file << "Alert ID,Type,Severity,Description,Timestamp\n";

        for (const auto& alert : report.alerts)
        {
            file
                << alert.id << ","
                << alert.type << ","
                << alert.severity << ","
                << "\"" << alert.description << "\"" << ","
                << alert.timestamp
                << "\n";
        }

        file.close();

        cout << "CSV exported successfully.\n";

        return true;
    }

    bool Exporter::exportHTML(const Report& report, const string& filename)
    {
        ofstream file(filename);

        if (!file.is_open())
        {
            cout << "Unable to create HTML file.\n";
            return false;
        }

        file << "<html><head><meta charset=\"utf-8\"><title>Network Report</title>";
        file << "<style>body{font-family:Arial,Helvetica,sans-serif;} table{border-collapse:collapse;width:100%;} th,td{border:1px solid #ccc;padding:8px;text-align:left;} th{background:#f4f4f4;}</style>";
        file << "</head><body>";

        file << "<h1>Network Monitoring Report</h1>";
        file << "<p><strong>Generated:</strong> " << report.generatedDate << "</p>";

        file << "<h2>Activity Summary</h2>";
        file << "<pre>" << report.activitySummary << "</pre>";

        file << "<h2>Security Findings</h2>";
        file << "<p>" << report.securityFindings << "</p>";

        file << "<h2>Recommendations</h2>";
        file << "<pre>" << report.recommendations << "</pre>";

        file << "<h2>Alerts</h2>";
        if (report.alerts.empty())
        {
            file << "<p>No alerts detected.</p>";
        }
        else
        {
            file << "<table><tr><th>ID</th><th>Type</th><th>Severity</th><th>Description</th><th>Timestamp</th></tr>";
            for (const auto &a : report.alerts)
            {
                file << "<tr>";
                file << "<td>" << a.id << "</td>";
                file << "<td>" << a.type << "</td>";
                file << "<td>" << a.severity << "</td>";
                file << "<td>" << a.description << "</td>";
                file << "<td>" << a.timestamp << "</td>";
                file << "</tr>";
            }
            file << "</table>";
        }

        file << "</body></html>";

        file.close();

        cout << "HTML report exported to " << filename << endl;

        return true;
    }