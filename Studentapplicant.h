#ifndef STUDENTAPPLICANT_H
#define STUDENTAPPLICANT_H
#include <iostream>
#include <string>

struct Applicant {
    int id;
    std::string name;
    std::string species;
    double chase_record;      // 0–100, higher is better (like GPA)
    double response_time_min; // minutes, lower is better (like a standardised test)
    double patrol_area_km2;   // km², higher is better (like extracurriculars)

    Applicant(int i, std::string n, std::string sp,
              double cr, double rt, double pa)
        : id(i), name(n), species(sp),
          chase_record(cr), response_time_min(rt), patrol_area_km2(pa) {}

    void display() const {
        std::cout << "ID: "       << id
                  << " | Name: "  << name
                  << " | Species: " << species
                  << " | Chase: " << chase_record
                  << " | Response: " << response_time_min << " min"
                  << " | Patrol: " << patrol_area_km2 << " km2\n";
    }
};
#endif
