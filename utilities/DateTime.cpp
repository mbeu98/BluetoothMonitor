#include "DateTime.hpp"

#include <chrono>
#include <sstream>

DateTime::DateTime(){
    auto now = std::chrono::system_clock::now();
    std::time_t timeNow = std::chrono::system_clock::to_time_t(now);
    std::tm local_tm{};
    localtime_s(&local_tm, &timeNow);
    this->year = local_tm.tm_year + 1900;
    this->month = local_tm.tm_mon + 1;
    this->day = local_tm.tm_mday;
    this->hour = local_tm.tm_hour;
    this->minute = local_tm.tm_min;
    this->second = local_tm.tm_sec;
    this->millisecond = 0;
}
DateTime::DateTime(unsigned short year, unsigned short month, unsigned short day, unsigned short hour, unsigned short minute, unsigned short second,unsigned short millisecond) {
    this->year = year;
    this->month = month;
    this->day = day;
    this->hour = hour;
    this->minute = minute;
    this->second = second;
    this->millisecond = millisecond;
}

DateTime::DateTime(SYSTEMTIME systemtime){
    GetLocalTime(&systemtime);
    this->year = systemtime.wYear;
    this->month = systemtime.wMonth;
    this->day = systemtime.wDay;
    this->hour = systemtime.wHour;
    this->minute = systemtime.wMinute;
    this->second = systemtime.wSecond;
    this->millisecond = systemtime.wMilliseconds;
}


unsigned short DateTime::getYear() const{ return this->year; }
unsigned short DateTime::getMonth() const{ return this->month; }
unsigned short DateTime::getDay() const{ return this->day; }
unsigned short DateTime::getHour() const{ return this->hour; }
unsigned short DateTime::getMinute() const{ return this->minute; }
unsigned short DateTime::getSecond() const{ return this->second; }
unsigned short DateTime::getMillisecond() const{ return this->millisecond; }


DateTime DateTime::difference(const DateTime& date1, const DateTime& date2) {
    const auto timePoint1 = dateTimeToTimePoint(date1);
    const auto timePoint2 = dateTimeToTimePoint(date2);
    const auto diff = timePoint2 - timePoint1;
    const unsigned int seconds = std::chrono::duration_cast<std::chrono::seconds>(diff).count();
    const auto dateTime = secondsToDateTime(seconds);
    return dateTime;
}

DateTime DateTime::secondsToDateTime(unsigned int seconds) {
    const unsigned int totalMinutes = seconds / 60;
    const unsigned int totalHours = totalMinutes / 60;
    const unsigned int totalDays = totalHours / 24;
    const unsigned int totalMonths = totalDays / 30;
    const unsigned int totalYears = totalMonths / 12;

    const unsigned int actualSeconds = seconds % 60;
    const unsigned int actualMinutes = totalMinutes % 60;
    const unsigned int actualHours = totalHours % 24;
    const unsigned int actualDays = totalDays % 30;
    const unsigned int actualMonths = totalMonths % 12;

    auto dateTime = DateTime(totalYears, actualMonths, actualDays, actualHours, actualMinutes, actualSeconds,0);
    return dateTime;

}

std::chrono::system_clock::time_point DateTime::dateTimeToTimePoint(const DateTime dateTime) {
    auto date = std::chrono::year_month_day{
        std::chrono::year{dateTime.getYear()},
        std::chrono::month{dateTime.getMonth()},
        std::chrono::day{dateTime.getDay()}
    };
    auto time = std::chrono::sys_days{date}
    + std::chrono::hours{dateTime.getHour()}
    + std::chrono::minutes{dateTime.getMinute()}
    + std::chrono::seconds{dateTime.getSecond()};
    + std::chrono::milliseconds{dateTime.getMillisecond()};

    return time;
}


std::string DateTime::toString(){
    if (this->hour == 0 && this->minute == 0 && this->second == 0 && this->millisecond == 0) {return std::string{"undefined"};}
    std::stringstream stream;
    stream << this->day << "/" << this->month << "/" << this->year << " - " << this->hour << ":" << this->minute << ":" << this->second << ":" << this->millisecond;
    return stream.str();
}