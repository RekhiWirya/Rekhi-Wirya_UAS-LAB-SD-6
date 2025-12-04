#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

int interpolationSearch(vector<int>& arr, int target) {
    int low = 0;
    int high = arr.size() - 1;
    
    while (low <= high && target >= arr[low] && target <= arr[high]) {
        if (low == high) {
            if (arr[low] == target) return low;
            return -1;
        }
        
        int pos = low + ((double)(high - low) / (arr[high] - arr[low])) * (target - arr[low]);
        
        if (arr[pos] == target)
            return pos;
        
        if (arr[pos] < target)
            low = pos + 1;
        else
            high = pos - 1;
    }
    return -1;
}

void findNearestSeats(vector<int>& seats, int target) {
    int closest = seats[0];
    int minDiff = abs(seats[0] - target);
    
    for (int seat : seats) {
        int diff = abs(seat - target);
        if (diff < minDiff) {
            minDiff = diff;
            closest = seat;
        }
    }
    
    cout << "\nOpsi kursi terdekat yang tersedia:\n";
    
    int left = -1, right = -1;
    for (int i = 0; i < seats.size(); i++) {
        if (seats[i] < target) {
            left = seats[i];
        }
        if (seats[i] > target && right == -1) {
            right = seats[i];
            break;
        }
    }
    
    if (left != -1) cout << "- Kursi " << left << " (sebelah kiri)\n";
    if (right != -1) cout << "- Kursi " << right << " (sebelah kanan)\n";
}

int main() {
    int n;
    cout << "Masukkan jumlah kursi tersedia: ";
    cin >> n;
    
    vector<int> availableSeats(n);
    cout << "Masukkan nomor kursi tersedia (terurut): ";
    for (int i = 0; i < n; i++) {
        cin >> availableSeats[i];
    }
    
    int targetSeat;
    cout << "Masukkan nomor kursi yang dicari: ";
    cin >> targetSeat;
    
    cout << "\n=== HASIL PENCARIAN KURSI ===" << endl;
    cout << "Kursi yang dicari: " << targetSeat << endl;
    
    int result = interpolationSearch(availableSeats, targetSeat);
    
    if (result != -1) {
        cout << "Status: TERSEDIA" << endl;
        cout << "Posisi index: " << result << endl;
        cout << "Nomor kursi: " << availableSeats[result] << endl;
    } else {
        cout << "Status: TIDAK TERSEDIA" << endl;
        findNearestSeats(availableSeats, targetSeat);
    }
    
    return 0;
}
