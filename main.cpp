#include <iostream>
#include <vector>
#include <map>
#include "Studentapplicant.h"
#include "Comparators.h"

int main() {
    std::vector<Applicant> candidates = create_candidate_pool();
    int slots = 5;

    std::cout << "=== Du's Ranger Camp of Animals — Selection Simulation ===\n";
    std::cout << "Total candidates: " << candidates.size() << "\n";
    std::cout << "Available slots:  " << slots << "\n";

    // ── Default weights (mirrors the historical DRC formula)
    //    Chase_Record: 0.4  |  Response_Time: -0.3  |  Patrol_Area: 0.2
    process_admissions(candidates, DRCComparator(), slots,
                       "Default Weights (Chase 0.4 | Response -0.3 | Patrol 0.2)");

    // ── Chase-Record-focused: reward sustained field performance above all
    process_admissions(candidates, DRCComparator(1.0, -0.1, 0.1), slots,
                       "Chase-Focused  (Chase 1.0 | Response -0.1 | Patrol 0.1)");

    // ── Speed-focused: reward fast response time above all
    process_admissions(candidates, DRCComparator(0.1, -1.0, 0.1), slots,
                       "Response-Focused (Chase 0.1 | Response -1.0 | Patrol 0.1)");

    // ── Balanced: equal weight to all three metrics
    process_admissions(candidates, DRCComparator(0.5, -0.5, 0.5), slots,
                       "Balanced       (Chase 0.5 | Response -0.5 | Patrol 0.5)");

    // ── Students: try your own weights by changing the three numbers below
    //    DRCComparator(chase_weight, response_weight, patrol_weight)
    //    Remember: response_weight should be negative (lower minutes = better)
    process_admissions(candidates, DRCComparator(0.4, -0.3, 0.2), slots,
                       "Your Custom Weights — modify the values above and re-run");

    std::cout << "\n=== Questions to Consider ===\n";
    std::cout << "1. Which weighting produces the most species-diverse top 5? Why?\n";
    std::cout << "2. Which species are selected under every weighting? Which never appear?\n";
    std::cout << "3. Can you find weights that select at least one Pig, Cow, or Elephant?\n";
    std::cout << "4. Is the metric that helps them most a fair metric? Why or why not?\n";
    std::cout << "5. Can any scoring formula be truly neutral?\n";

    return 0;
}
