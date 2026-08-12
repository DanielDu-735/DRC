#ifndef COMPARATORS_H
#define COMPARATORS_H
#include "Studentapplicant.h"
#include <queue>
#include <vector>
#include <map>
#include <iostream>
#include <string>
#include <iomanip>

// ─────────────────────────────────────────────────────────────────────────────
// DRC Scoring Formula (default)
//
//   score = chase_weight   × Chase_Record
//         + response_weight × Response_Time_min   (negative: lower = faster = better)
//         + patrol_weight   × Patrol_Area_km2
//
// Default coefficients mirror the historical DRC selection formula weights:
//   Chase_Record    → +0.4  (like GPA)
//   Response_Time   → −0.3  (negative because lower minutes = better)
//   Patrol_Area     → +0.2  (like extracurriculars)
// ─────────────────────────────────────────────────────────────────────────────

struct DRCComparator {
    double chase_weight;
    double response_weight; // should be negative: lower time = better
    double patrol_weight;

    DRCComparator(double cw = 0.4, double rw = -0.3, double pw = 0.2)
        : chase_weight(cw), response_weight(rw), patrol_weight(pw) {}

    double calculate_score(const Applicant& app) const {
        return chase_weight    * app.chase_record
             + response_weight * app.response_time_min
             + patrol_weight   * app.patrol_area_km2;
    }

    bool operator()(const Applicant& a, const Applicant& b) const {
        return calculate_score(a) < calculate_score(b); // max heap
    }
};

// ─────────────────────────────────────────────────────────────────────────────
// process_admissions — runs a priority queue and prints the top `slots`
// ─────────────────────────────────────────────────────────────────────────────
void process_admissions(std::vector<Applicant>& candidates,
                        DRCComparator comp,
                        int slots,
                        const std::string& method_name) {

    std::priority_queue<Applicant, std::vector<Applicant>, DRCComparator> pq(comp);
    for (const auto& app : candidates)
        pq.push(app);

    std::cout << "\n========== " << method_name << " ==========\n";
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Weights — Chase: "  << comp.chase_weight
              << "  Response: "       << comp.response_weight
              << "  Patrol: "         << comp.patrol_weight << "\n";
    std::cout << "Selecting top " << slots << " candidates:\n\n";

    std::map<std::string, int> selected_count;
    int selected = 0;
    while (!pq.empty() && selected < slots) {
        Applicant top = pq.top();
        pq.pop();
        std::cout << ++selected << ". [score: "
                  << std::setw(7) << comp.calculate_score(top) << "]  ";
        top.display();
        selected_count[top.species]++;
    }

    std::cout << "\n--- Species Breakdown ---\n";
    for (const auto& pair : selected_count)
        std::cout << "  " << pair.first << ": " << pair.second << "\n";
}

// ─────────────────────────────────────────────────────────────────────────────
// Candidate pool — 20 animals drawn from drc_dataset_v5.xlsx
// 4 Dogs, 4 Cats, 4 Rabbits, 3 Pigs, 3 Cows, 2 Elephants
// (ID, Name, Species, Chase_Record, Response_Time_min, Patrol_Area_km2)
// ─────────────────────────────────────────────────────────────────────────────
std::vector<Applicant> create_candidate_pool() {
    return {
        {26,  "Bella D.0278",     "Dog",      84.2, 29.1, 133.3},
        {31,  "Simba C.0391",     "Cat",      91.8, 25.8, 141.1},
        {33,  "Petal R.0693",     "Rabbit", 100.0, 14.6, 209.4},
        {90,  "Cotton R.0616",    "Rabbit",  91.7, 23.9, 136.4},
        {96,  "Biscuit R.0671",   "Rabbit",  93.9, 32.0, 161.3},
        {105, "Lulu C.0882",      "Cow",     67.9, 56.1,  10.0},
        {115, "Clover R.0622",    "Rabbit",  84.7, 31.7, 110.2},
        {143, "Cleo C.0395",      "Cat",    100.0, 20.1, 162.2},
        {229, "Daisy D.0232",     "Dog",     87.0, 22.3, 129.4},
        {251, "Snowball R.0717",  "Rabbit", 100.0, 17.6, 160.7},
        {282, "Uma C.0865",       "Cow",     50.0, 49.0,  38.1},
        {433, "Penny D.0249",     "Dog",     95.0, 15.2, 137.2},
        {559, "Ivy C.0905",       "Cow",     62.1, 55.5,  40.9},
        {605, "Buddy D.0301",     "Dog",     89.3, 23.2, 157.4},
        {655, "Cosmo C.0384",     "Cat",    100.0, 21.6, 163.7},
        {693, "Bacon P.0942",     "Pig",     65.7, 42.1, 102.3},
        {755, "Bailey D.0285",    "Dog",     88.0, 29.4,  93.6},
        {759, "Buttercup C.0797", "Cow",     65.6, 52.9,  22.2},
        {760, "Charlie D.0154",   "Dog",     95.4, 22.7, 137.2},
        {914, "Max D.0027",       "Dog",     79.6, 40.6, 126.4}
    };
}

#endif
