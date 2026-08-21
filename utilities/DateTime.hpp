#ifndef DATETIME_HPP
#define DATETIME_HPP
#include <iostream>
#include <windows.h>
#include <chrono>

class DateTime {
public:
    DateTime();
    explicit DateTime(SYSTEMTIME systemtime);
    DateTime(unsigned short year, unsigned short month, unsigned short day, unsigned short hour, unsigned short minute, unsigned short second, unsigned short millisecond);
    ~DateTime() = default;
    std::string toString();
    static DateTime difference(const DateTime& date1, const DateTime& date2);
    [[nodiscard]] unsigned short getYear() const;
    [[nodiscard]] unsigned short getMonth() const;
    [[nodiscard]] unsigned short getDay() const;
    [[nodiscard]] unsigned short getHour() const;
    [[nodiscard]] unsigned short getMinute() const;
    [[nodiscard]] unsigned short getSecond() const;
    [[nodiscard]] unsigned short getMillisecond() const;

private:
    unsigned short year;
    unsigned short month;
    unsigned short day;
    unsigned short hour;
    unsigned short minute;
    unsigned short second;
    unsigned short millisecond;

    static std::chrono::system_clock::time_point dateTimeToTimePoint(DateTime dateTime);
    static DateTime secondsToDateTime(unsigned int seconds);
};



#endif //DATETIME_HPP
