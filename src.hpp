// Implementation for ACMOJ Problem 2994 - Memo
#ifndef SRC_HPP
#define SRC_HPP

#include <iostream>
#include <vector>
#include <utility>

#include "event.h"

// Implement the custom notification by delegating to base and appending generator output.
inline std::string CustomNotifyLateEvent::GetNotification(int n) const {
  // 1) Call base implementation (NotifyLateEvent::GetNotification)
  std::string base = NotifyLateEvent::GetNotification(n);
  // 2) Call generator to produce personalized text
  std::string extra = generator_ ? generator_(n) : std::string();
  // 3) Concatenate
  return base + extra;
}

class Memo {
 public:
  Memo() = delete;

  // Simulate hours 1..duration inclusive.
  explicit Memo(int duration) : duration_(duration), current_(0) {
    if (duration_ < 0) duration_ = 0;
    schedule_.assign(static_cast<size_t>(duration_ + 1), {});
  }

  ~Memo() = default;  // does not own events

  // Add an event pointer (not owned). Pre-schedule its future notifications.
  void AddEvent(const Event* event) {
    if (!event) return;
    // Preserve overall insertion order by pushing occurrences in the order we add events.
    const int dl = event->GetDeadline();
    const int now = current_;

    if (auto ne = dynamic_cast<const NormalEvent*>(event)) {
      (void)ne;
      if (dl > now && dl <= duration_) {
        schedule_[dl].push_back({event, 0});
      }
      return;
    }

    if (auto nb = dynamic_cast<const NotifyBeforeEvent*>(event)) {
      int pre_t = dl - nb->GetNotifyTime() + 1;
      if (pre_t > now && pre_t >= 1 && pre_t <= duration_) {
        schedule_[pre_t].push_back({event, 0});
      }
      if (dl > now && dl <= duration_) {
        schedule_[dl].push_back({event, 1});
      }
      return;
    }

    if (auto nl = dynamic_cast<const NotifyLateEvent*>(event)) {
      // Deadline notification (n=0)
      if (dl > now && dl <= duration_) {
        schedule_[dl].push_back({event, 0});
      }
      // Late notifications at dl + k*freq for k>=1
      int freq = nl->GetFrequency();
      if (freq > 0) {
        // Find first k so that t = dl + k*freq > now
        long long k = 1;
        if (now >= dl) {
          long long delta = static_cast<long long>(now - dl);
          k = delta / freq + 1; // smallest k with dl + k*freq > now
        }
        for (long long t = static_cast<long long>(dl) + k * freq, n = k; t <= duration_; t += freq, ++n) {
          if (t > now && t >= 1) {
            schedule_[static_cast<size_t>(t)].push_back({event, static_cast<int>(n)});
          }
        }
      }
      return;
    }
  }

  // Advance one hour and emit notifications for this hour.
  void Tick() {
    if (current_ >= duration_) return;  // nothing more to simulate
    ++current_;

    if (current_ <= duration_) {
      auto &occurs = schedule_[current_];
      for (const auto &occ : occurs) {
        const Event* e = occ.first;
        int n = occ.second;
        if (e && !e->IsComplete()) {
          std::cout << e->GetNotification(n) << '\n';
        }
      }
    }
  }

 private:
  int duration_{0};
  int current_{0};
  // schedule_[t] stores list of (event*, n) to notify at hour t
  std::vector<std::vector<std::pair<const Event*, int>>> schedule_{};
};

#endif  // SRC_HPP
