#include <iostream>
#include <vector>


// Projeto_1_ASA


struct Plate {
    int length, width;
};


struct Piece {
    int length, width, price;
};


// Creates pieces with opposite dimension of those already present
void duplicatePieces(std::vector<Piece>& pieces) {
    size_t originalSize = pieces.size();

    for (size_t i = 0; i < originalSize; ++i) {
        const auto& piece = pieces[i];
        Piece oppositePiece = {piece.width, piece.length, piece.price};
        pieces.push_back(oppositePiece);
    }
}


// Inserts the pieces's prices into the table
void start_table(std::vector<std::vector<int>>& dp, Plate originalPlate,
                const std::vector<Piece>& pieces) {

    for (const auto& piece : pieces) {
        if (piece.length <= originalPlate.length && 
            piece.width <= originalPlate.width) {

            dp[piece.length][piece.width] = 
                std::max(dp[piece.length][piece.width], piece.price);
        }
    }
}


// Fills the table using dynamic programming
void fill_table(std::vector<std::vector<int>>& dp, Plate originalPlate,
                std::vector<Piece>& pieces) {

    for (int i = 1; i <= originalPlate.length; ++i) {
        for (int j = 1; j <= originalPlate.width; ++j) {
            
            // Divides the problem into subproblems
            for (int l = 1; l <= i/2; ++l) {
                dp[i][j] = std::max(dp[i][j], dp[i - l][j] + dp[l][j]);
            }
            
            for (int w = 1; w <= j/2; ++w) {
                dp[i][j] = std::max(dp[i][j], dp[i][j - w] + dp[i][w]);
            }
        }
    }
}


// Prints the maximum value
void print_maxValue(const std::vector<std::vector<int>>& dp, 
                    Plate originalPlate) {

    int max_value = dp[originalPlate.length][originalPlate.width];
    std::cout << max_value << std::endl;
}


int main() {

    // Improves the performance of input/output operations
    std::ios_base::sync_with_stdio(false);

    // Retrives the plate's dimension
    Plate originalPlate;
    std::cin >> originalPlate.length >> originalPlate.width;

    // Retrives the number of types of pieces to be produced
    int nr_types;
    std::cin >> nr_types;

    // A new vector with the types of pieces to be produced is created
    std::vector<Piece> pieces(nr_types);

    // Retrives the informations related to each type of piece
    for (int i = 0; i < nr_types; ++i) {
        std::cin >> pieces[i].length >> pieces[i].width >> pieces[i].price;
    }

    duplicatePieces(pieces);

    // Initializes the dynamic programming table
    std::vector<std::vector<int>> dp(originalPlate.length + 1, 
                std::vector<int>(originalPlate.width + 1, 0));

    start_table(dp, originalPlate, pieces);
    fill_table(dp, originalPlate, pieces);
    print_maxValue(dp, originalPlate);

    return 0;
}
