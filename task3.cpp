#include <opencv2/opencv.hpp>
#include <iostream>

using namespace std;
using namespace cv;

Mat image, processed;

void showMenu() {
    cout << "\n===== IMAGE PROCESSING TOOL =====\n";
    cout << "1. Load Image\n";
    cout << "2. Display Image\n";
    cout << "3. Grayscale Filter\n";
    cout << "4. Blur Filter\n";
    cout << "5. Sharpen Filter\n";
    cout << "6. Adjust Brightness & Contrast\n";
    cout << "7. Crop Image\n";
    cout << "8. Resize Image\n";
    cout << "9. Save Image\n";
    cout << "0. Exit\n";
    cout << "Choose an option: ";
}

int main() {
    int choice;

    while (true) {
        showMenu();
        cin >> choice;

        if (choice == 0) break;

        switch (choice) {
        case 1: {
            string path;
            cout << "Enter image path: ";
            cin >> path;
            image = imread(path);
            if (image.empty()) {
                cout << "Error loading image!\n";
            } else {
                processed = image.clone();
                cout << "Image loaded successfully.\n";
            }
            break;
        }

        case 2:
            if (!processed.empty()) {
                imshow("Image", processed);
                waitKey(0);
                destroyAllWindows();
            } else {
                cout << "No image loaded.\n";
            }
            break;

        case 3:
            if (!processed.empty()) {
                cvtColor(processed, processed, COLOR_BGR2GRAY);
                cout << "Grayscale applied.\n";
            }
            break;

        case 4:
            if (!processed.empty()) {
                GaussianBlur(processed, processed, Size(7, 7), 0);
                cout << "Blur applied.\n";
            }
            break;

        case 5:
            if (!processed.empty()) {
                Mat kernel = (Mat_<float>(3, 3) <<
                    0, -1, 0,
                   -1, 5, -1,
                    0, -1, 0);
                filter2D(processed, processed, -1, kernel);
                cout << "Sharpen applied.\n";
            }
            break;

        case 6:
            if (!processed.empty()) {
                double alpha;
                int beta;
                cout << "Enter contrast (1.0 - 3.0): ";
                cin >> alpha;
                cout << "Enter brightness (-100 to 100): ";
                cin >> beta;
                processed.convertTo(processed, -1, alpha, beta);
                cout << "Brightness & contrast adjusted.\n";
            }
            break;

        case 7:
            if (!processed.empty()) {
                int x, y, w, h;
                cout << "Enter x y width height: ";
                cin >> x >> y >> w >> h;
                Rect crop(x, y, w, h);
                processed = processed(crop);
                cout << "Image cropped.\n";
            }
            break;

        case 8:
            if (!processed.empty()) {
                int width, height;
                cout << "Enter new width & height: ";
                cin >> width >> height;
                resize(processed, processed, Size(width, height));
                cout << "Image resized.\n";
            }
            break;

        case 9:
            if (!processed.empty()) {
                string out;
                cout << "Enter output filename (e.g., output.jpg): ";
                cin >> out;
                imwrite(out, processed);
                cout << "Image saved successfully.\n";
            }
            break;

        default:
            cout << "Invalid option!\n";
        }
    }

    return 0;
}