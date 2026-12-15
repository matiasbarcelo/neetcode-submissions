#include <deque>
#include <map>

class LRUCache {
private:
    map<int, int> le_step_map;
    map<int, int> le_value_map;
    int le_capacity;
    int current_step;

public:
    LRUCache(int capacity) {
        le_capacity = capacity;
        current_step = 0;
    }

    void cache_refresh(int key){
        // if the key's already in there or the capacity wouldn't be exceeded:
        // just update key to the latest step
        if (le_step_map.contains(key) or le_step_map.size() + 1 <= le_capacity){
            le_step_map[key] = current_step;
            return;
        }

        // otherwise, find the oldest key and kick it out
        int min_key;
        int min_step;
        bool first_key = true;

        // this is O(capacity) which is O(1) if capacity is a constant
        for (const auto& [key, step_num] : le_step_map){
            if (first_key){
                min_key = key;
                min_step = step_num;
                first_key = false;
                continue;
            }

            if (step_num < min_step){
                min_key = key;
                min_step = step_num;
            }
        }
        // get rid of that oldest key in both maps
        le_step_map.erase(min_key);
        le_value_map.erase(min_key);

        // and then add the key to the step map
        le_step_map[key] = current_step;
    }
    
    int get(int key) {
        // increment the current step by 1
        current_step++;

        if (le_value_map.contains(key)){
            // update the cache since it's in there
            cache_refresh(key);
            return le_value_map[key];
        }
        else{
            return -1;
        }
    }
    
    void put(int key, int value) {
        // increment the current step by 1
        current_step++;

        // refresh the cache
        cache_refresh(key);
        le_value_map[key] = value;
    }
};
