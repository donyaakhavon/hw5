#ifndef RECCHECK
#include <set>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
// add or remove necessary headers as you please

#endif

#include "schedwork.h"

using namespace std;

// a constant that can be used to indicate an INVALID 
// worker ID if that is useful to your implementation.
// Feel free to not use or delete.
static const Worker_T INVALID_ID = (unsigned int)-1;


// Add prototypes for any helper functions here

// Add your implementation of schedule() and other helper functions here

static bool fillSchedule(
    const AvailabilityMatrix& avail,
    size_t dailyNeed,
    size_t maxShifts,
    DailySchedule& sched, 
    vector<size_t>& shiftsUsed,  // pass by reference
    size_t day, 
    size_t slot
);

bool schedule(
    const AvailabilityMatrix& avail,
    const size_t dailyNeed,
    const size_t maxShifts,
    DailySchedule& sched
)
{
    if(avail.size() == 0U){
        return false;
    }
    sched.clear();
    // Add your code below

    size_t nDays = avail.size();
    size_t nWorkers = avail[0].size();

    // initialize the schedule: nDays x dailyNeed, all INVALID_ID
    sched.assign(nDays, vector<Worker_T>(dailyNeed, INVALID_ID));

    // track shifts each worker has been assigned with

    vector<size_t> shiftsUsed(nWorkers, 0);

    // start recursive backtracking from day 0 to slot 0
    return fillSchedule(avail, dailyNeed, maxShifts, sched, shiftsUsed, 0, 0);

}

// recursive backtracking helper
static bool fillSchedule(
    const AvailabilityMatrix& avail,
    size_t dailyNeed,
    size_t maxShifts,
    DailySchedule& sched, 
    vector<size_t>& shiftsUsed, 
    size_t day, 
    size_t slot
) 
{
    size_t nDays = avail.size();
    size_t nWorkers = avail[0].size();

    // all days filled successfully

    if(day == nDays) {
        return true;
    }
  

    // finished all slots for this day move to the next
    if(slot == dailyNeed) {
        return fillSchedule(avail, dailyNeed, maxShifts, sched, shiftsUsed, day + 1, 0);
    }
    // try assigning each worker to day and slot
    for(Worker_T w = 0; w < nWorkers; ++w) {
        if (!avail[day][w]) {
            continue;
        }
        // respect maxShifts
        if(shiftsUsed[w] >= maxShifts) {
            continue;
        }
        // eh? avoid scheduling same worker twice 
        bool alreadyScheduledToday = false;
        for (size_t j = 0; j <slot; ++j) {
            if(sched[day][j]==w) {
                alreadyScheduledToday = true; 
                break;
            }
        }
        if(alreadyScheduledToday) {
            continue;
        }
        // choose worker w for this slot
        sched[day][slot] = w;
        ++shiftsUsed[w];

        // recurse to fill next slot/day
        if(fillSchedule(avail, dailyNeed, maxShifts, sched, shiftsUsed, day, slot+1)) {
            return true;
        }
        // backtracking
        --shiftsUsed[w];
        sched[day][slot] = INVALID_ID;
    }
    // no valid worker assignment for this slot
    return false; 
}

