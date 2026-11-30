class Cashier {
private:
    unordered_map<int, int> priceMap;
    int n, discount;
    int customerCount;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        customerCount = 0;

        for (int i = 0; i < products.size(); i++) {
            priceMap[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        customerCount++;

        double bill = 0;

        for (int i = 0; i < product.size(); i++) {
            bill += 1LL * priceMap[product[i]] * amount[i];
        }

        if (customerCount % n == 0) {
            bill *= (100 - discount) / 100.0;
        }

        return bill;
    }
};