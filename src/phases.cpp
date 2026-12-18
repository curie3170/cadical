#include "internal.hpp"
#include <fstream>
#include <string>
#include <iostream>

namespace CaDiCaL {

void Internal::read_init_phases_from_file (const std::string &path) {
  std::ifstream file (path);
  if (!file.is_open ()) abort ();
  std::string token;
  int ext = 0, count = 0;
  while (file >> token) {
    if (++ext > external->max_var) break;
    int phase = token == "1" ? 1 : token == "0" ? -1 : 0;
    if (!phase) continue;
    int lit = external->e2i[ext];
    if (!lit) continue;
    const int idx = abs (lit);
    if (lit < 0) phase = -phase;
    // Initialize saved phase once as well (not forced; search overwrites it).
    phases.saved[idx] = phases.target[idx] = phases.best[idx] = phase;
    count++;
  }
  printf ("c init-phase: applied to saved/target/best (initial only) (%d variables)\n", count);
  fflush (stdout);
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
