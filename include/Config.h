#ifndef CONFIG_H
#define CONFIG_H

// Simple configuration constants for Analyzer thresholds
namespace Config {
    // Thresholds for alerts
    constexpr int EXCESSIVE_REQUESTS_THRESHOLD = 100;
    constexpr int FAILED_LOGIN_THRESHOLD = 5;
    constexpr int TRAFFIC_SPIKE_HOURLY_THRESHOLD = 500;
}

#endif
