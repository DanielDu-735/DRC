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
        // Dogs
        {3,  "Max D.0102",      "Dog",      93.4, 30.6, 112.7},
        {5,  "Molly D.0059",    "Dog",      69.1, 29.7, 120.9},
        {7,  "Penny D.0324",    "Dog",      94.2, 17.8, 138.9},
        {12, "Lola D.0045",     "Dog",      95.8, 20.1, 157.3},
        // Cats
        {4,  "Luna C.0440",     "Cat",      87.0, 27.0, 133.8},
        {9,  "Whiskers C.0412", "Cat",      99.0, 28.1, 136.5},
        {17, "Pumpkin C.0524",  "Cat",      97.9, 31.5, 151.1},
        {20, "Pumpkin C.0424",  "Cat",     100.0, 25.8, 175.0},
        // Rabbits
        {18, "Cotton R.0766",   "Rabbit",  100.0, 23.8, 172.6},
        {22, "Patches R.0610",  "Rabbit",   84.5, 41.6, 114.1},
        {23, "Mopsy R.0677",    "Rabbit",   81.7, 36.4, 105.2},
        {27, "Bramble R.0678",  "Rabbit",  100.0, 23.0, 173.2},
        // Pigs
        {8,  "Snickers P.0975", "Pig",      48.5, 56.8,  70.0},
        {41, "Piglet P.1066",   "Pig",      69.8, 45.4,  71.0},
        {45, "Porkchop P.0951", "Pig",      60.1, 46.8,  59.4},
        // Cows
        {2,  "Violet C.0866",   "Cow",      62.8, 42.9,  27.7},
        {10, "Jersey C.0856",   "Cow",      89.0, 51.0,  31.9},
        {11, "Moo C.0821",      "Cow",      60.3, 57.3,  29.0},
        // Elephants
        {1,  "Sahara E.1179",   "Elephant", 98.9, 43.6,  10.0},
        {6,  "Nelly E.1121",    "Elephant", 100.0,51.7,  10.0},
    };
}

#endif
