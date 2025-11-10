#include "internal.hpp"
#include <fstream>
#include <string>
#include <iostream>

namespace CaDiCaL {

void Internal::read_init_phases_from_file(const std::string &path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "[CaDiCaL] Failed to open phase init file: " << path << std::endl;
        return;
    }

    std::string token;
    int var = 1;  // 1-based
    int n_pos = 0, n_neg = 0, n_skip = 0, n_unknown = 0;

    while (file >> token) {
        if (var > max_var) break;

        if (token == "1") {
            phases.saved[var] = 1;    // true phase
            n_pos++;
        } else if (token == "0") {
            phases.saved[var] = -1;   // false phase
            n_neg++;
        } else if (token == "d" || token == "D") {
            // don't care: leave default
            n_skip++;
        } else {
            std::cerr << "[CaDiCaL] Warning: unknown token '" << token
                      << "' at var " << var << ", treating as don't care.\n";
            n_unknown++;
        }
        var++;
    }
    file.close();
    // std::cout << "[CaDiCaL] Initialized " << initialized
    //           << " variable phases from file: " << path << " (max_var=" << max_var << ")\n";
    std::cout << "[CaDiCaL] Init phases parsed from '" << path
              << "': +1=" << n_pos
              << ", -1=" << n_neg
              << ", skipped=" << n_skip
              << ", unknown=" << n_unknown
              << ", total=" << (var-1)
              << " of max_var=" << max_var << std::endl;

}


void Internal::copy_phases (vector<signed char> &dst) {
  START (copy);
  for (auto i : vars)
    dst[i] = phases.saved[i];
  STOP (copy);
}

void Internal::clear_phases (vector<signed char> &dst) {
  START (copy);
  for (auto i : vars)
    dst[i] = 0;
  STOP (copy);
}

void Internal::phase (int lit) {
  const int idx = vidx (lit);
  signed char old_forced_phase = phases.forced[idx];
  signed char new_forced_phase = sign (lit);
  if (old_forced_phase == new_forced_phase) {
    LOG ("forced phase remains at %d", old_forced_phase * idx);
    return;
  }
  if (old_forced_phase)
    LOG ("overwriting old forced phase %d", old_forced_phase * idx);
  LOG ("new forced phase %d", new_forced_phase * idx);
  phases.forced[idx] = new_forced_phase;
}

void Internal::unphase (int lit) {
  const int idx = vidx (lit);
  signed char old_forced_phase = phases.forced[idx];
  if (!old_forced_phase) {
    LOG ("forced phase of %d already reset", lit);
    return;
  }
  LOG ("clearing old forced phase %d", old_forced_phase * idx);
  phases.forced[idx] = 0;
}

} // namespace CaDiCaL
