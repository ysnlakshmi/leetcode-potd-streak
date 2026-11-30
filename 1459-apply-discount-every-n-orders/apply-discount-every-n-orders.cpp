class Cashier {
private:
    int n;
    double discountFactor;
    int customerCount;
    int priceMap[201];

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discountFactor = (100.0 - discount) / 100.0;
        this->customerCount = 0;
        
        for (size_t i = 0; i < products.size(); ++i) {
            priceMap[products[i]] = prices[i];
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        customerCount++;
        
        double subtotal = 0.0;
        for (size_t i = 0; i < product.size(); ++i) {
            subtotal += static_cast<double>(priceMap[product[i]]) * amount[i];
        }
        
        if (customerCount % n == 0) {
            return subtotal * discountFactor;
        }
        
        return subtotal;
    }
};