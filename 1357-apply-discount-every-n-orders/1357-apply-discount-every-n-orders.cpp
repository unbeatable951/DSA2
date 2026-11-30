#include <unordered_map>
#include <vector>

using namespace std;

class Cashier {
private:
    int n;
    int discount;
    int customerCount;
    unordered_map<int, int> priceMap;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        this->customerCount = 0;
        priceMap.reserve(products.size());
        for (size_t i = 0; i < products.size(); ++i) {
            priceMap[products[i]] = prices[i];
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        customerCount++;
        long long subtotal = 0;
        for (size_t j = 0; j < product.size(); ++j) {
            subtotal += static_cast<long long>(priceMap[product[j]]) * amount[j];
        }
        
        double finalBill = static_cast<double>(subtotal);
        if (customerCount % n == 0) {
            finalBill = finalBill * ((100.0 - discount) / 100.0);
        }
        return finalBill;
    }
};
/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */