#include <iostream>
#include <regex>
#include <string>

std::string validateIPAddress(const std::string& ip) {
    std::string error;
    std::smatch match;

    // 正则表达式匹配 IPv4 地址
    std::regex ipv4_regex("^((25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\\.){3}(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)$");
    if (std::regex_match(ip, match, ipv4_regex)) {
        return "IPv4";
    }
    else {
        error = "Invalid IPv4 address: ";
        for (size_t i = 0; i < ip.length(); ++i) {
            if (std::isdigit(ip[i])) {
                int num = std::stoi(ip.substr(i, 1));
                if (num == 0 && i != 0 && ip[i - 1] == '.') {
                    error += "Leading zero is not allowed at position " + std::to_string(i) + ". ";
                    break;
                }
            }
            else if (ip[i] != '.') {
                error += "Invalid character at position " + std::to_string(i) + ". ";
                break;
            }
        }
    }

    // 正则表达式匹配 IPv6 地址
    std::regex ipv6_regex("^([0-9a-fA-F]{1,4}:){7}[0-9a-fA-F]{1,4}$");
    if (std::regex_match(ip, match, ipv6_regex)) {
        return "IPv6";
    }
    else {
        error = "Invalid IPv6 address: ";
        for (size_t i = 0; i < ip.length(); ++i) {
            if (!std::isxdigit(ip[i]) && ip[i] != ':') {
                error += "Invalid character at position " + std::to_string(i) + ". ";
                break;
            }
        }
    }

    // 正则表达式匹配 MAC 地址
    std::regex mac_regex("^([0-9a-fA-F]{2}[:-]){5}([0-9a-fA-F]{2})$");
    if (std::regex_match(ip, match, mac_regex)) {
        return "MAC";
    }
    else {
        error = "Invalid MAC address: ";
        for (size_t i = 0; i < ip.length(); ++i) {
            if (!std::isxdigit(ip[i]) && (ip[i] != ':' && ip[i] != '-')) {
                error += "Invalid character at position " + std::to_string(i) + ". ";
                break;
            }
        }
    }

    return error;
}

int main() {
    //std::string test_ip = "172.16.254.01";
    //std::cout << validateIPAddress(test_ip) << std::endl;

    //test_ip = "2001:0db8:85a3:0:0:8A2E:0370:7334";
    //std::cout << validateIPAddress(test_ip) << std::endl;

    //test_ip = "01:23:45:67:89:ab";
    //std::cout << validateIPAddress(test_ip) << std::endl;
    std::string test_ip ;
    std::cin >> test_ip;
    std::cout << validateIPAddress(test_ip) << std::endl;

    return 0;
}