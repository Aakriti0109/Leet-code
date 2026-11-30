class Cashier {
private:
    unordered_map<int, int> priceMap;
    int n, discount;
    int count;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        count = 0;

        for (int i = 0; i < products.size(); i++) {
            priceMap[products[i]] = prices[i];
        }
    }

    double getBill(const vector<int>& product, const vector<int>& amount) {
        count++;

        double bill = 0;

        for (int i = 0; i < product.size(); i++) {
            bill += priceMap[product[i]] * amount[i];
        }

        if (count % n == 0) {
            bill = bill * (100 - discount) / 100.0;
        }

        return bill;
    }
};
