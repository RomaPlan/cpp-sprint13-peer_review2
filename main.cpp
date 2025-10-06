#include <algorithm>
#include <iostream>
#include <string>
#include <sstream>
#include <vector>

using namespace std;

// разработайте класс домена
class Domain {
public:
    // конструктор должен позволять конструирование из string, с сигнатурой определитесь сами
    explicit Domain(string_view domain) {
        domain_ = string(domain.rbegin(), domain.rend()) + "."s;
    }
    
    // разработайте operator==
    bool operator==(const Domain& other) const noexcept {
        return domain_ == other.domain_;
    }

    bool operator<(const Domain& other) const noexcept {
        return domain_ < other.domain_;
    }

    // разработайте метод IsSubdomain, принимающий другой домен и возвращающий true, если this его поддомен
    bool IsSubdomain(const Domain& domain) const noexcept {
        
        return domain_.compare(0,
                               domain.GetValue().size(),
                               domain.GetValue()) == 0;
    }

    const string& GetValue() const {
        return domain_;
    }

    string& GetValue() {
        return domain_;
    }

private:
    string domain_{};
};

class DomainChecker {
public:
    // конструктор должен принимать список запрещённых доменов через пару итераторов
    template <typename InputIt>
    DomainChecker(InputIt begin, InputIt end) {
        std::vector<Domain> all_domains(begin, end);
        sort(all_domains.begin(),
             all_domains.end());
        forbidden_ = AbsorbSubdomains(std::move(all_domains));
    }

    // разработайте метод IsForbidden, возвращающий true, если домен запрещён
    bool IsForbidden(const Domain& domain) const noexcept {
        auto it = upper_bound(forbidden_.begin(),
                              forbidden_.end(),
                              domain);

        return (it != forbidden_.begin() && domain.IsSubdomain(*(--it))) ? true
                                                                         : false;
    }

private:
    static vector<Domain> AbsorbSubdomains(vector<Domain> domains) {
        domains.erase(unique(begin(domains),
                             end(domains),
                             [](const Domain& lhs, const Domain& rhs) {return lhs.IsSubdomain(rhs) || rhs.IsSubdomain(lhs);
                             }),
                      end(domains));
        return domains;
    }

private:
    vector<Domain> forbidden_{};
};

// разработайте функцию ReadDomains, читающую заданное количество доменов из стандартного входа
vector<Domain> ReadDomains(istream& input, size_t count) {
    vector<Domain> result;
    result.reserve(count);

    while (count --> 0) {
        string line;
    getline(input, line);
        result.emplace_back(Domain(std::move(line)));
    }

    return result;
}

template <typename Number>
Number ReadNumberOnLine(istream& input) {
    string line;
    getline(input, line);

    Number num;
    std::istringstream(line) >> num;

    return num;
}

int main() {
    const std::vector<Domain> forbidden_domains = ReadDomains(cin, ReadNumberOnLine<size_t>(cin));
    DomainChecker checker(forbidden_domains.begin(), forbidden_domains.end());

    const std::vector<Domain> test_domains = ReadDomains(cin, ReadNumberOnLine<size_t>(cin));
    for (const Domain& domain : test_domains) {
        cout << (checker.IsForbidden(domain) ? "Bad"sv : "Good"sv) << endl;
    }
}
