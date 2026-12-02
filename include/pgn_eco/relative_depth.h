#ifndef PGN_ECO_RELATIVE_DEPTH_H
#define PGN_ECO_RELATIVE_DEPTH_H

#include <climits>
#include <string>

namespace gambitree {

/* Deterministic left-to-right selection of non-overlapping exact four-ply
   cycles. Call observe once for every consecutive legal main-line position,
   starting with root ply 0 in the constructor. Keys must be Position::opening_key
   values, so castling and legally usable en-passant rights are included. */
class NeutralCycleTracker {
public:
    explicit NeutralCycleTracker(const std::string& root_key)
        : last_ply_(0), next_allowed_start_(0), cycles_(0), sequence_valid_(true)
    {
        keys_[0] = root_key;
    }

    bool observe(const std::string& key, int ply)
    {
        if (!sequence_valid_ || ply != last_ply_ + 1) {
            sequence_valid_ = false;
            return false;
        }
        keys_[ply % 5] = key;
        bool accepted = false;
        if (ply >= 4) {
            const int start = ply - 4;
            if (start >= next_allowed_start_ &&
                keys_[start % 5] == keys_[ply % 5]) {
                ++cycles_;
                next_allowed_start_ = ply;
                accepted = true;
            }
        }
        last_ply_ = ply;
        return accepted;
    }

    unsigned long cycles() const { return cycles_; }
    int next_allowed_start() const { return next_allowed_start_; }
    int first_future_cycle_start(int current_ply) const
    {
        const int earliest_window = current_ply > 3 ? current_ply - 3 : 0;
        return next_allowed_start_ > earliest_window ?
            next_allowed_start_ : earliest_window;
    }
    bool sequence_valid() const { return sequence_valid_; }

private:
    std::string keys_[5];
    int last_ply_;
    int next_allowed_start_;
    unsigned long cycles_;
    bool sequence_valid_;
};

inline int compensated_game_ply(int game_ply, unsigned long cycles)
{
    /* A PGN record is size-bounded well below INT_MAX, and disjoint cycles
       consume four actual plies each. */
    return game_ply - 4 * static_cast<int>(cycles);
}

inline bool relative_reference_eligible(int game_ply, int reference_ply,
                                        unsigned long cycles)
{
    if (game_ply < 0 || reference_ply < 0) return false;
    const int adjusted = compensated_game_ply(game_ply, cycles);
    const int latest = reference_ply > INT_MAX - 6 ? INT_MAX : reference_ply + 6;
    return reference_ply <= adjusted && adjusted <= latest;
}

/* A match cannot occur after this point if neither the current effective
   ply nor the earliest still-possible future cycle start can meet the deepest
   reference plus tolerance. A pending cycle can lower the adjusted ply only
   to its start; later cycle starts cannot have a smaller adjusted ply. */
inline bool relative_search_exhausted(int game_ply, int maximum_reference_ply,
                                      unsigned long completed_cycles,
                                      int earliest_future_cycle_start)
{
    if (game_ply < 0 || maximum_reference_ply < 0) return false;
    const int threshold = maximum_reference_ply > INT_MAX - 6 ?
        INT_MAX : maximum_reference_ply + 6;
    const int current = compensated_game_ply(game_ply, completed_cycles);
    const int pending = compensated_game_ply(earliest_future_cycle_start,
                                              completed_cycles);
    return current > threshold && pending > threshold;
}

} // namespace gambitree

#endif
