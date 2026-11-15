#include <iostream>
#include <cassert>
#include <string>
#include "big_int.h"

void print_separator(const std::string &title) {
    std::cout << "\n========================================\n";
    std::cout << " " << title << "\n";
    std::cout << "========================================\n";
}

// ---- Các hằng số test cỡ 512-bit (thập phân) ----
// 2^511
static const std::string POW2_511 =
    "6703903964971298549787012499102923063739682910296196688861780721860882015036773488400937149083451713845015929093243025426876941405973284973216824503042048";

// A ~ 509-bit, B ~ 499-bit
static const std::string A_STR =
    "2379734430175481499345439833265056262232523762676044943625729072016924739295040177741420776329891713711854687851973177960566824094578147616886612298150389";
static const std::string B_STR =
    "2624690389858481672322775717103758509157427551317260850185688142828317191289079547990055848873048857819747022216028576298794360256365434133908455632524";

// C, D ~ 255-bit / 249-bit (để C*D vẫn vừa 512-bit)
static const std::string C_STR =
    "30240384261810606588077241862506549598743716740764347586458855526705688226097";
static const std::string D_STR =
    "1242021864238155443609141504800814363436082709688269924641918847292069355193";

// Kết quả kỳ vọng
static const std::string SUM_STR =
    "2382359120565339981017762608982160020741681190227362204475914760159753056486329257289410832178764762569674434874189206536865618454834513051020520753782913";
static const std::string DIFF_STR =
    "2377109739785623017673117057547952503723366335124727682775543383874096422103751098193430720481018664854034940829757149384268029734321782182752703842517865";
static const std::string PROD_STR =
    "37559218436132185738276782283125647231721589963420984110171264123340402617242135869189856585296732088283925453791672152699333852975336301840442785071721";
static const std::string QUOT_STR = "906";
static const std::string REM_STR =
    "1764936963697104221005033569051052935894401182606613357495614614469363987134107262430177250909448527163885724251287833859133702311064291565551495083645";
static const std::string A_DIV_1000_STR =
    "2379734430175481499345439833265056262232523762676044943625729072016924739295040177741420776329891713711854687851973177960566824094578147616886612298150";

// V ~ 400-bit (dùng cho test shift)
static const std::string V_STR =
    "1893012367469858658665083608920983184231114050460727777548887161751921647406257827857415017005134709731537719299537047263";

void test_constructors_and_display() {
    print_separator("TEST 1: Constructors & String Parsing");

    uint512_t default_val;
    std::cout << "[Default Constructor] -> is_zero: " << (default_val.is_zero() ? "true" : "false")
              << " | Dec: ";
    default_val.print_dec();
    std::cout << "\n";

    uint64_t raw_num = 18446744073709551615ULL; // Max uint64_t
    uint512_t val_u64(raw_num);
    std::cout << "[uint64_t Constructor] Input: " << raw_num << " | Dec: ";
    val_u64.print_dec();
    std::cout << " | Hex: ";
    val_u64.print_hex();
    std::cout << "\n";

    // 2^511 = 0x8000...0 (bit cao nhất của số 512-bit)
    uint512_t val_str(POW2_511);
    std::cout << "[String Constructor] Input (2^511): " << POW2_511 << "\n";
    std::cout << " -> Dec: ";
    val_str.print_dec();
    std::cout << "\n -> Hex: ";
    val_str.print_hex();
    std::cout << "\n";
}

void test_comparisons() {
    print_separator("TEST 2: Comparison Operators");

    uint512_t x(A_STR);
    uint512_t y(POW2_511); // lớn hơn A
    uint512_t z(A_STR);

    std::cout << "x = "; x.print_dec(); std::cout << "\n";
    std::cout << "y = "; y.print_dec(); std::cout << "\n";
    std::cout << "z = "; z.print_dec(); std::cout << " (equal to x)\n\n";

    std::cout << "x == z : " << (x == z ? "TRUE" : "FALSE") << "\n";
    std::cout << "x != y : " << (x != y ? "TRUE" : "FALSE") << "\n";
    std::cout << "x < y  : " << (x < y ? "TRUE" : "FALSE") << "\n";
    std::cout << "y > x  : " << (y > x ? "TRUE" : "FALSE") << "\n";
    std::cout << "x <= z : " << (x <= z ? "TRUE" : "FALSE") << "\n";
    std::cout << "y >= x : " << (y >= x ? "TRUE" : "FALSE") << "\n";

    assert(x == z);
    assert(x != y);
    assert(x < y);
    assert(y > x);
    assert(x <= z);
    assert(y >= x);
}

void test_arithmetic() {
    print_separator("TEST 3: Arithmetic Operations (+, -, *, /, %)");

    uint512_t a(A_STR);
    uint512_t b(B_STR);

    std::cout << "Operand A = "; a.print_dec(); std::cout << "\n";
    std::cout << "Operand B = "; b.print_dec(); std::cout << "\n\n";

    // Addition
    uint512_t sum = a + b;
    std::cout << " [+] A + B = "; sum.print_dec(); std::cout << "\n";
    assert(sum == uint512_t(SUM_STR));

    // Subtraction
    uint512_t diff = a - b;
    std::cout << " [-] A - B = "; diff.print_dec(); std::cout << "\n";
    assert(diff == uint512_t(DIFF_STR));

    // Multiplication (dùng C, D ~255-bit để tích vẫn nằm trong 512-bit)
    uint512_t c(C_STR);
    uint512_t d(D_STR);
    std::cout << " Operand C = "; c.print_dec(); std::cout << "\n";
    std::cout << " Operand D = "; d.print_dec(); std::cout << "\n";
    uint512_t prod = c * d;
    std::cout << " [*] C * D = "; prod.print_dec(); std::cout << "\n";
    assert(prod == uint512_t(PROD_STR));

    // Scalar Division / Modulo
    uint64_t scalar = 1000ULL;
    uint512_t s_div = a / scalar;
    uint64_t s_mod = a % scalar;
    std::cout << " [/] A / " << scalar << " = "; s_div.print_dec(); std::cout << "\n";
    std::cout << " [%] A % " << scalar << " = " << s_mod << "\n";
    assert(s_div == uint512_t(A_DIV_1000_STR));
    assert(s_mod == 389ULL);

    // BigInt Division / Modulo
    uint512_t bi_div = a / b;
    uint512_t bi_mod = a % b;
    std::cout << " [/] A / B = "; bi_div.print_dec(); std::cout << "\n";
    std::cout << " [%] A % B = "; bi_mod.print_dec(); std::cout << "\n";
    assert(bi_div == uint512_t(QUOT_STR));
    assert(bi_mod == uint512_t(REM_STR));
}

void test_bitwise_and_utility() {
    print_separator("TEST 4: Bitwise & Utility Operations");

    uint512_t val(V_STR);
    std::cout << "Initial Value = "; val.print_dec(); std::cout << "\n";
    std::cout << "Is Odd? " << (val.is_odd() ? "YES" : "NO") << "\n\n";

    // Shift Left
    uint8_t shift_l = 10;
    uint512_t l_shifted = val << shift_l;
    std::cout << " [<<] Value << " << (int)shift_l << " =\n   Dec: ";
    l_shifted.print_dec();
    std::cout << "\n   Hex: ";
    l_shifted.print_hex();
    std::cout << "\n\n";

    // Shift Right
    uint8_t shift_r = 10;
    uint512_t r_shifted = l_shifted >> shift_r;
    std::cout << " [>>] ShiftedValue >> " << (int)shift_r << " =\n   Dec: ";
    r_shifted.print_dec();
    std::cout << "\n   Hex: ";
    r_shifted.print_hex();
    std::cout << "\n";

    assert(r_shifted == val); // dịch trái rồi dịch phải cùng số bit phải ra số ban đầu
}

int main() {
    try {
        std::cout << "\n========================================\n";
        std::cout << "   DETAILED uint512_t TEST SUITE (LAB 01)\n";
        std::cout << "========================================\n";

        test_constructors_and_display();
        test_comparisons();
        test_arithmetic();
        test_bitwise_and_utility();

        std::cout << "\n========================================\n";
        std::cout << "   ALL DETAILED TESTS PASSED SUCCESS!   \n";
        std::cout << "========================================\n";
    } catch (const std::exception &ex) {
        std::cerr << "\n[ERROR EXCEPTION] " << ex.what() << "\n";
        return 1;
    }
    return 0;
}