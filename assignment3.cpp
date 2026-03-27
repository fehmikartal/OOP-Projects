/* UML Diyagramı:
İçi Boş Elmas: aggregation, birliktelik. network birden fazla layer nesnesine sahip ama network silinirse layerlara bir şey olmaz.
İçi Dolu Elmas: composition, kompozisyon. Layer ölürse Matrix de ölür. Baklavanın olduğu taraf sahip.
Ok işareti: association, ilişki. Layer, Activation'ı kullanıyor ama herhangi bir life-cycle bağı yok.
*/

#include <iostream>
#include <cmath>
#include <cstring>

using std::cout; using std::cin; using std::endl;

class Matrix {
    public:
        Matrix(int rowInput, int colInput);
        Matrix operator+(const Matrix& in_object);
        Matrix operator*(const Matrix& in_object);
        float* operator[](int bracket_input);
        ~Matrix();
        void print();
        int getRows();
        int getCols();
    private:
        float** data;      // data[row][column];
        int rows;           // number of rows
        int cols;           // number of cols
};

Matrix::Matrix(int rowInput, int colInput) {
    rows = rowInput;
    cols = colInput;

    data = new float*[rows];           // 2 aşamada 2D array oluşturma
    for (int i = 0; i < rows; i++) {
        data[i] = new float[cols];
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            data[i][j] = 0;
        }
    }
}

Matrix Matrix::operator+(const Matrix& in_object) {
    if (rows != in_object.rows || cols != in_object.cols) {
        cout << "ERROR: The rows & cols of the matrices are not equal!" << endl;
        return *this;
    }

    Matrix result_matrix {rows, cols};

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result_matrix[i][j] = data[i][j] + in_object.data[i][j];
        }
    }

    return result_matrix;
}

Matrix Matrix::operator*(const Matrix& in_object) {
    if (cols != in_object.rows) {
        cout << "ERROR: A's cols are not equal to B's rows!" << endl;
        return *this;
    }

    Matrix result_matrix {rows, in_object.cols};

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < in_object.cols; j++) {
            float temp_result = 0;
            for (int k = 0; k < cols; k++) {
                temp_result += data[i][k] * in_object.data[k][j];
            }
            result_matrix.data[i][j] = temp_result;
        }
    }

    return result_matrix;
}

float* Matrix::operator[](int bracket_input) {
    return data[bracket_input];         // A[3][5] -> A.data[3][5]
}

Matrix::~Matrix() {
    for (int i = 0; i < rows; i++) {
        delete[] data[i];
    }
    delete[] data;
}

void Matrix::print() {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << data[i][j] << " ";
        }
        cout << "\n";
    }
}

int Matrix::getRows() {
    return rows;
}

int Matrix::getCols() {
    return cols;
}

/* ------------------- */

class Activation {
    public:
        Activation(const char* typeInput);
        ~Activation();
        float operator()(float in_number);
    private:
        char* type;
        float relu(float in_number);
        float sigmoid(float in_number);
};

Activation::Activation(const char* typeInput) {
    type = new char[strlen(typeInput) + 1];
    strcpy(type, typeInput);
}

Activation::~Activation() {
    delete[] type;
}

float Activation::operator()(float in_number) {
    if (!strcmp(type, "relu")) {
        return relu(in_number);
    } else if (!strcmp (type, "sigmoid")) {
        return sigmoid(in_number);
    } else {
        return in_number;   // hata durumu, kodun compile edilebilmesi için eklendi.
    }
}

float Activation::relu(float in_number) {     // f(x) = max(0,x)
    if (in_number > 0) {
        return in_number;
    } else {
        return 0;
    }
}

float Activation::sigmoid(float in_number) {  // f(x) = 1/(1+e^-x), produces a value in [0,1]
    return 1/(1+exp(-in_number));
}

/* ------------------ */

class Layer {
    public:
        Layer(int inputSize, int outputSize, Activation& act);
        Matrix forward(Matrix input);
        void initializeWeights();
    private:
        Matrix weights;
        Matrix biases;
        Activation& activation;
};

Layer::Layer(int inputSize, int outputSize, Activation& act) : weights{inputSize,outputSize}, biases{1,outputSize}, activation {act} {
    // Activation& referans olduğu için, diğerleri de Default Constructor'ı OLMAYAN
    // bir sınıfta olduğu için Member Initializer List'te tanımlanması gerekir.
    initializeWeights();
}

Matrix Layer::forward(Matrix input) {
    Matrix result_matrix = (input * weights) + biases; // operator+ & operator*
    for (int i = 0; i < result_matrix.getRows(); i++) {
        for (int j = 0; j < result_matrix.getCols(); j++) {
            result_matrix[i][j] = activation(result_matrix[i][j]);  // operator[]
        }
    }

    return result_matrix;
}

void Layer::initializeWeights() {
    for (int i = 0; i < weights.getRows(); i++) {
        for (int j = 0; j < weights.getCols(); j++) {
            weights[i][j] = ((float) rand() / RAND_MAX);    // between 0-1
        }
    }
}

/* ---------------- */

class Network {
    public:
        Network(int maxLayers);
        ~Network();
        bool addLayer(Layer& layer);
        Matrix forward(Matrix input);
        int getLayerCount();
    private:
        Layer** layers;
        int layer_count;
        int max_layers;
};

Network::Network(int maxLayers) : layer_count {0}, max_layers {maxLayers} {
    layers = new Layer*[max_layers];

    for (int i = 0; i < max_layers; i++) {
        layers[i] = nullptr;
    }
}

Network::~Network() {
    delete[] layers;        // pdf'teki "without taking ownership" ifadesinden dolayı içindeki layer'ları teker teker silmiyoruz, çünkü onların sahibi değil.
}

bool Network::addLayer(Layer& layer) {
    if (layer_count < max_layers) {
        layers[layer_count] = &layer;
        layer_count++;
        return true;
    } else {
        return false;
    }
}

Matrix Network::forward(Matrix input) {
    if (layer_count == 0) {
        return input;
    }

    Matrix current_output = layers[0]->forward(input);

    for (int i = 1; i < layer_count; i++) {
        current_output = layers[i]->forward(current_output);
    }

    return current_output;
}

int Network::getLayerCount() {
    return layer_count;
}

int main()
{
    // 1. Rastgele sayı üreticiyi başlat (Time(0) kullanımı tavsiye edilir) 
    srand(time(0));

    // 2. Aktivasyon fonksiyonlarını oluştur 
    Activation relu{"relu"};
    Activation sigmoid{"sigmoid"};

    // 3. XOR problemi için basit bir sinir ağı oluştur 
    // Girdi katmanı: 2 nöron 
    // Gizli katman: ReLU aktivasyonlu 3 nöron 
    // Çıktı katmanı: Sigmoid aktivasyonlu 1 nöron 

    // Katmanları oluştur 
    Layer hiddenLayer{2, 3, relu};
    Layer outputLayer{3, 1, sigmoid};

    // Maksimum 2 katmanlı ağı oluştur ve katmanları ekle 
    Network network{2}; 
    network.addLayer(hiddenLayer); 
    network.addLayer(outputLayer); 

    std::cout << "Neural Network with " << network.getLayerCount() << " layers created." << std::endl; 

    // 4. XOR problemi için giriş verilerini oluştur 
    // [0,0], [0,1], [1,0], [1,1] 
    Matrix input{4, 2}; 
    
    input[0][0] = 0.0f; 
    input[0][1] = 0.0f; 
    
    input[1][0] = 0.0f; 
    input[1][1] = 1.0f; 
    
    input[2][0] = 1.0f; 
    input[2][1] = 0.0f; 
    
    input[3][0] = 1.0f; 
    input[3][1] = 1.0f; 

    std::cout << "Input data:" << std::endl; 
    input.print(); 

    // 5. Ağ üzerinden ileri besleme (Forward pass) yap 
    Matrix output = network.forward(input); 

    std::cout << "Network output:" << std::endl; 
    output.print(); 

    // Bilgilendirme notları [cite: 312, 314]
    std::cout << "Note: Since weights are randomly initialized, the output won't match XOR truth table yet." << std::endl; 
    std::cout << "Training would be needed to adjust weights for correct predictions." << std::endl; 

    return 0;
}