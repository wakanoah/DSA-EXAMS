#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
 
struct Vendor {
    int id;
    std::string name;
    int dues; // dues measured in thousands of shillings
};
 
class VendorRegister {
private:
    std::vector<Vendor> records; // ranking order after rank()
    std::vector<Vendor> byId;    // always kept in ascending ID order
 
    // Merge two sections in descending dues order.
    // Taking from the left when dues are equal preserves stability.
    void merge(std::vector<Vendor>& a, int left, int mid, int right) {
        std::vector<Vendor> temp;
        int i = left;
        int j = mid + 1;
 
        while (i <= mid && j <= right) {
            if (a[i].dues >= a[j].dues) {
                temp.push_back(a[i]);
                ++i;
            } else {
                temp.push_back(a[j]);
                ++j;
            }
        }
        while (i <= mid) temp.push_back(a[i++]);
        while (j <= right) temp.push_back(a[j++]);
 
        for (std::size_t k = 0; k < temp.size(); ++k)
            a[left + static_cast<int>(k)] = temp[k];
    }
 
    // Divide the list into halves, sort each half, then merge.
    void mergeSort(std::vector<Vendor>& a, int left, int right) {
        if (left >= right) return;
 
        int mid = left + (right - left) / 2;
        mergeSort(a, left, mid);
        mergeSort(a, mid + 1, right);
        merge(a, left, mid, right);
    }
 
public:
    // Add a vendor. Duplicate IDs are rejected.
    // The ID index is kept sorted using binary-search position + vector insert.
    bool add(int id, const std::string& name, int dues) {
        int lo = 0;
        int hi = static_cast<int>(byId.size());
 
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (byId[mid].id < id) lo = mid + 1;
            else hi = mid;
        }
 
        if (lo < static_cast<int>(byId.size()) && byId[lo].id == id)
            return false;
 
        Vendor v{id, name, dues};
        records.push_back(v); // preserves the arrival order for stable ranking
        byId.insert(byId.begin() + lo, v); // insertion shifts later items: O(n)
        return true;
    }
 
    // Required ranking: highest dues first, using our own Merge Sort.
    void rank() {
        if (records.size() < 2) return;
        mergeSort(records, 0, static_cast<int>(records.size()) - 1);
    }
 
    // Manual iterative Binary Search on the ID-sorted index.
    const Vendor* findById(int id) const {
        int lo = 0;
        int hi = static_cast<int>(byId.size()) - 1;
 
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (byId[mid].id == id) return &byId[mid];
            if (byId[mid].id < id) lo = mid + 1;
            else hi = mid - 1;
        }
        return nullptr;
    }
 
    void printRanking() const {
        if (records.empty()) {
            std::cout << "Register is empty.\n";
            return;
        }
        for (const Vendor& v : records)
            std::cout << v.id << "  " << v.name
                      << "  " << v.dues << "\n";
    }
 
    bool empty() const { return records.empty(); }
};
 
int main() {
    VendorRegister reg;
    reg.add(1, "Akello", 45);
    reg.add(2, "Babirye", 20);
    reg.add(3, "Ochieng", 35);
    reg.add(4, "Dembe", 20);
    reg.add(5, "Ekwaru", 50);
    reg.add(6, "Faith", 10);
    reg.add(7, "Gulu", 35);
    reg.add(8, "Hassan", 15);
 
    reg.rank();
    std::cout << "Ranking (highest dues first):\n";
    reg.printRanking();
 
    const Vendor* found = reg.findById(3);
    if (found)
        std::cout << "Found ID 3: " << found->name << "\n";
    else
        std::cout << "Vendor not found.\n";
 
    return 0;
}
