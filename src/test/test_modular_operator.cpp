#include <iostream>
#include <cassert>
#include <string>
#include "big_int.h"
#include "modular_operator.h"

void print_separator(const std::string &title) {
    std::cout << "\n========================================\n";
    std::cout << " " << title << "\n";
    std::cout << "========================================\n";
}

// Kiểm tra + in kết quả
#define CHECK(name, actual, expected)                                   \
    do {                                                                \
        uint512_t _act = (actual);                                      \
        uint512_t _exp = (expected);                                    \
        std::cout << " " << (name) << " : ";                            \
        _act.print_dec();                                               \
        std::cout << (_act == _exp ? "  [OK]" : "  [FAIL]") << "\n";    \
        assert(_act == _exp);                                           \
    } while (0)

// ---- Số nguyên tố p ~511-bit ----
static const std::string P_STR =
    "5098666829598602697273106220776298357442758111294568600379233498407819458845029440636134921896595265842259814061470307790094383223312278655311241489612483";

// a, b < p
static const std::string A_STR =
    "5070373398358107947439339793492476425629554056944869751848186105844167857702415410245808388796386880076928225333546688999509644184490843040607696830461779";
static const std::string B_STR =
    "2859717994537705247014530805958938535413085663416363411409144395456895132683752235620059622797514562675348781958279891810230905387112975603700064719380813";

// Số mũ ~128-bit
static const std::string E_STR = "301000429789334920311398081812035116992";

// big1, big2 > p (để test việc tự rút gọn mod p)
static const std::string BIG1_STR =
    "5119709540450929721631195302033652866854668898289261624592001143144555069885282745702525803639380439252622590974634455105601271723196189013828363730975684";
static const std::string BIG2_STR =
    "6490394110818984036579615678381218703442890083697794279723175698026821032982812208360480653736548108876226244295596704451172727137354477438662448140541414";

// ---- Kết quả kỳ vọng ----
static const std::string ADD_AB =
    "2831424563297210497180764378675116603599881609066664562878097002893243531541138205229733089697306176910017193230356273019646166348291539988996520060230109";
static const std::string MUL_AB =
    "427306170906247299603513618416200331478775056587410973845250982287772297428642078785532644199524923738758830271391775003095103301999046451717644360197403";
static const std::string POW_AE =
    "2547190325537196215688729205714637101395442424578345198404205509560226297200054131690685623546414962371044304354332132217215926337426694886173428131884598";

static const std::string ADD_BIG =
    "1412769992072708363664598538862274855412042759397918703556709844355737185178036072790736613582738016444329207147290543976585232413926109141868328892292132";
static const std::string MUL_BIG =
    "2399870836636505060158751000275054861290918441810835966858428615244666469412156906557240968018468852804887167938959094695445747622958669830687953297584491";
static const std::string POW_BIG =
    "701650764992398208277820064174790553270315666683372075693988738951552547294892360601936048562642504349845566393097786379280055077188801505704950673102103";

// a^(p-2) mod p (nghịch đảo của a theo định lý Fermat)
static const std::string INV_A =
    "367479900339422671597893745022368819941659821719418981476024834995633382897971302480539590005374618051649227304496222769927723307726138962800835264718100";

// ----------------------------------------------------------------
void test_small_values() {
    print_separator("TEST 1: Small values (sanity check)");

    uint512_t p(11), x(7), y(5);

    CHECK("add_mod(7,5,11)      = 1 ", add_mod(x, y, p), uint512_t(1));
    CHECK("add_mod_fast(7,5,11) = 1 ", add_mod_fast(x, y, p), uint512_t(1));
    CHECK("add_mod(3,4,11)      = 7 ", add_mod(uint512_t(3), uint512_t(4), p), uint512_t(7));
    CHECK("mul_mod(7,5,11)      = 2 ", mul_mod(x, y, p), uint512_t(2));
    CHECK("mul_mod(10,10,11)    = 1 ", mul_mod(uint512_t(10), uint512_t(10), p), uint512_t(1));
    CHECK("pow_mod(2,10,1000)   = 24", pow_mod(uint512_t(2), uint512_t(10), uint512_t(1000)),
          uint512_t(24));
    CHECK("pow_mod(3,4,5)       = 1 ", pow_mod(uint512_t(3), uint512_t(4), uint512_t(5)),
          uint512_t(1));
    CHECK("pow_mod(5,3,13)      = 8 ", pow_mod(uint512_t(5), uint512_t(3), uint512_t(13)),
          uint512_t(8));
}

void test_edge_cases() {
    print_separator("TEST 2: Edge cases (0, 1, p-1)");

    uint512_t p(P_STR);
    uint512_t zero(0), one(1);
    uint512_t pm1 = p - one;

    CHECK("add_mod(0,0,p)       = 0  ", add_mod(zero, zero, p), zero);
    CHECK("add_mod(p-1,1,p)     = 0  ", add_mod(pm1, one, p), zero);
    CHECK("add_mod(p-1,p-1,p)   = p-2", add_mod(pm1, pm1, p), p - uint512_t(2));
    CHECK("add_mod_fast(p-1,1,p)= 0  ", add_mod_fast(pm1, one, p), zero);
    CHECK("add_mod(p,0,p)       = 0  ", add_mod(p, zero, p), zero);   // p % p = 0

    CHECK("mul_mod(0,x,p)       = 0  ", mul_mod(zero, uint512_t(A_STR), p), zero);
    CHECK("mul_mod(1,x,p)       = x  ", mul_mod(one, uint512_t(A_STR), p), uint512_t(A_STR));
    CHECK("mul_mod(p-1,p-1,p)   = 1  ", mul_mod(pm1, pm1, p), one);
    CHECK("mul_mod(p,x,p)       = 0  ", mul_mod(p, uint512_t(A_STR), p), zero);

    CHECK("pow_mod(x,0,p)       = 1  ", pow_mod(uint512_t(A_STR), zero, p), one);
    CHECK("pow_mod(x,1,p)       = x  ", pow_mod(uint512_t(A_STR), one, p), uint512_t(A_STR));
    CHECK("pow_mod(0,5,p)       = 0  ", pow_mod(zero, uint512_t(5), p), zero);
    CHECK("pow_mod(1,e,p)       = 1  ", pow_mod(one, uint512_t(E_STR), p), one);
    CHECK("pow_mod(p-1,2,p)     = 1  ", pow_mod(pm1, uint512_t(2), p), one);
    CHECK("pow_mod(p-1,3,p)     = p-1", pow_mod(pm1, uint512_t(3), p), pm1);
}

void test_add_mod_512() {
    print_separator("TEST 3: add_mod / add_mod_fast with 512-bit numbers");

    uint512_t p(P_STR), a(A_STR), b(B_STR);

    std::cout << " p = "; p.print_dec(); std::cout << "\n";
    std::cout << " a = "; a.print_dec(); std::cout << "\n";
    std::cout << " b = "; b.print_dec(); std::cout << "\n\n";

    CHECK("add_mod(a,b,p)      ", add_mod(a, b, p), uint512_t(ADD_AB));
    CHECK("add_mod_fast(a,b,p) ", add_mod_fast(a, b, p), uint512_t(ADD_AB));
    CHECK("add_mod(b,a,p) [commutative]", add_mod(b, a, p), uint512_t(ADD_AB));

    // Đầu vào > p: add_mod phải tự rút gọn
    uint512_t big1(BIG1_STR), big2(BIG2_STR);
    assert(big1 > p && big2 > p);
    CHECK("add_mod(big1,big2,p) [inputs > p]", add_mod(big1, big2, p), uint512_t(ADD_BIG));

    // (a + b) - b == a (mod p)
    uint512_t s = add_mod(a, b, p);
    uint512_t neg_b = p - b;
    CHECK("(a+b) + (p-b) = a   ", add_mod(s, neg_b, p), a);
}

void test_mul_mod_512() {
    print_separator("TEST 4: mul_mod with 512-bit numbers");

    uint512_t p(P_STR), a(A_STR), b(B_STR);

    CHECK("mul_mod(a,b,p)      ", mul_mod(a, b, p), uint512_t(MUL_AB));
    CHECK("mul_mod(b,a,p) [commutative]", mul_mod(b, a, p), uint512_t(MUL_AB));

    uint512_t big1(BIG1_STR), big2(BIG2_STR);
    CHECK("mul_mod(big1,big2,p) [inputs > p]", mul_mod(big1, big2, p), uint512_t(MUL_BIG));

    // Tính chất phân phối: a*(b+c) == a*b + a*c (mod p)
    uint512_t c(BIG1_STR);
    c = c % p;
    uint512_t lhs = mul_mod(a, add_mod(b, c, p), p);
    uint512_t rhs = add_mod(mul_mod(a, b, p), mul_mod(a, c, p), p);
    CHECK("a*(b+c) == a*b + a*c", lhs, rhs);
}

void test_pow_mod_512() {
    print_separator("TEST 5: pow_mod with 512-bit modulus");

    uint512_t p(P_STR), a(A_STR), e(E_STR);

    CHECK("pow_mod(a,e,p)      ", pow_mod(a, e, p), uint512_t(POW_AE));

    uint512_t big1(BIG1_STR);
    CHECK("pow_mod(big1,e,p) [base > p]", pow_mod(big1, e, p), uint512_t(POW_BIG));

    // a^(x+y) == a^x * a^y (mod p)
    uint512_t x(123456789ULL), y(987654321ULL);
    uint512_t l = pow_mod(a, x + y, p);
    uint512_t r = mul_mod(pow_mod(a, x, p), pow_mod(a, y, p), p);
    CHECK("a^(x+y) == a^x * a^y", l, r);
}

void test_fermat() {
    print_separator("TEST 6: Fermat's little theorem (p prime, ~511-bit)");

    uint512_t p(P_STR), a(A_STR), one(1);

    // a^(p-1) = 1 (mod p)   (số mũ 511-bit -> chạy chậm)
    CHECK("a^(p-1) mod p = 1   ", pow_mod(a, p - one, p), one);

    // a^(p-2) = a^-1  =>  a * a^(p-2) = 1
    uint512_t inv = pow_mod(a, p - uint512_t(2), p);
    CHECK("a^(p-2) mod p [inverse]", inv, uint512_t(INV_A));
    CHECK("a * a^-1 mod p = 1  ", mul_mod(a, inv, p), one);
}

int main() {
    try {
        std::cout << "\n========================================\n";
        std::cout << "   MODULAR OPERATOR TEST SUITE (uint512_t)\n";
        std::cout << "========================================\n";

        test_small_values();
        test_edge_cases();
        test_add_mod_512();
        test_mul_mod_512();
        test_pow_mod_512();
        test_fermat();   // nặng nhất, nếu chạy quá chậm có thể comment lại

        std::cout << "\n========================================\n";
        std::cout << "   ALL MODULAR TESTS PASSED SUCCESS!    \n";
        std::cout << "========================================\n";
    } catch (const std::exception &ex) {
        std::cerr << "\n[ERROR EXCEPTION] " << ex.what() << "\n";
        return 1;
    }
    return 0;
}