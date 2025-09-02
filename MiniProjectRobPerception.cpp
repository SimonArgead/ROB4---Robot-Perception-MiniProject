#include <opencv2\core.hpp>
#include <opencv2\highgui.hpp>
#include <opencv2\imgproc.hpp>
#include <iostream>

using namespace cv;
using namespace std;

struct features //features that we will be using.
{
	int contourIndex;
	int area;
	int perimeter;
	bool hasHole;
	float elongation;
};

//Here we have the classes that we will be using later on.
class Knife {
public:
	int area;
	int perimeter;
	bool hasHole;
	float elongation;
};

class Scissors {
public:
	int area;
	int perimeter;
	bool hasHole;
	float elongation;
};

class Spoon {
public:
	int area;
	int perimeter;
	bool hasHole;
	float elongation;
};

class Spatel {
public:
	int area;
	int perimeter;
	bool hasHole;
	float elongation;
};


void main()
{
	Mat img = imread("C:\\Users\\shans\\OneDrive\\Skrivebord\\AAU\\SimonIMG.jpg"); //Load the picture
    	
	Mat newImg = Mat(img.rows, img.cols, CV_8U);
	Mat thresImg = Mat(img.rows, img.cols, CV_8U);					  //we make a threshold of the image.
	Mat contourImg = Mat(img.size(), CV_8UC3, Scalar(255, 255, 255)); //We make a contour image

	double wr = 0.3;
	double wg = 0.4;
	double wb = 0.3;

	for (int x = 0; x < img.cols; x++) {
		for (int y = 0; y < img.rows; y++) {
			newImg.at<uchar>(y, x) = wr * img.at<Vec3b>(y, x)[0] + wg * img.at<Vec3b>(y, x)[0] + wb * img.at<Vec3b>(y, x)[0];
			if (newImg.at<uchar>(y, x) > 100) thresImg.at<uchar>(y, x) = 255;
			else thresImg.at<uchar>(y, x) = 0;
		}
	}

	//We now make morphology in order to clear the binary colour image
	Mat morphIMG = Mat(thresImg.rows, thresImg.cols, CV_8U);
	
	Mat element = getStructuringElement(MORPH_RECT, Size(10, 10));

	morphologyEx(thresImg, morphIMG, MORPH_OPEN, element);
	morphologyEx(thresImg, morphIMG, MORPH_CLOSE, element);
	//We start with an open. Otherwise, the scissors will disappear.
	//Doing it in this order WILL create noise on the picture, but that's a sacrifice we will have to make


   	//BLOB analysis to find objects.
	//We begin by finding the contours
	vector<vector<Point>> contours; //contours vector
	vector<Vec4i> hierarchy;		//hierarchy vector

	findContours(morphIMG, contours, hierarchy, RETR_TREE, CHAIN_APPROX_NONE);

	vector<features> featVec;		//feature vector

	//We're going through all contours and we only consider external contours (can be seen from the hierarchy-parent = -1)
	//Save contour index and features in vector
	//We also calculate the information about the objects
	for (int i = 0; i < contours.size(); i++) {

		//cout << "processing object: " << i << endl;
		//The above line can be used to keep track of which objects are being processed. 

		if (hierarchy[i][3] == -1) {							
			features f;
			f.contourIndex = i;									//The number of the contour/object
			f.area = contourArea(contours[i]);					//Defining how the area of an object should be calculated (it says it's the area of contour i)
			f.perimeter = arcLength(contours[i], true);			//Same for the perimeter of an object (it says it's the arc length around object i)
			f.hasHole = (hierarchy[i][2] == -1) ? false : true; //Here we determine if it has a hole or not. If we were to say hierarchy 1, we'd get objects within objects

			RotatedRect box = minAreaRect(contours[i]);			
			f.elongation = max(box.size.width / box.size.height, box.size.height / box.size.width); //How should the elongation be calculated/defined

			//cout << "Object " << i << " Area= " << f.area << "; perimiter= " << f.perimeter << "; has hole: " << f.hasHole << "; elongation= " << f.elongation << endl;
			//The above line will give us all the information about the objects in the image. It is not essential, so it can be left as a comment
			

			featVec.push_back(f); //element is pushed into a vector. Could also say: add/insert an element at the end of the vector.
		} else {
			//cout << "Object " << i << " is part of another object and will be disregarded later, so another object will take this objects number" << endl;
		}	//The above line can be used to see if any and which objects does not meet the hierarchy requirement and are part of another object.

	}

	//Here we make a loop through contours that we saved in vector. Here we can manually tell the computer how to sort the objects.
	
	for (int i = 0; i < featVec.size(); i++) {
		// show spoon in red:
		if (featVec[i].hasHole == false && featVec[i].area < 4000 && featVec[i].area > 10) {
			drawContours(contourImg, contours, featVec[i].contourIndex, Scalar(0, 0, 255), 1);
			Spoon spoon1;
			cout << "The spoon is object " << i << " on the picture. Does it have a hole? " << featVec[i].hasHole;
			cout << " So that's a no. Its area is: " << featVec[i].area << " It has preimeter: " << featVec[i].perimeter << " and last, elongation: " << featVec[i].elongation << endl;
		}

		//show scissors in green:
		if (featVec[i].hasHole == true && featVec[i].area < 3000) {	
			drawContours(contourImg, contours, featVec[i].contourIndex, Scalar(0, 100, 0), 1);
			Scissors scissors1;
			cout << "The scissors is object " << i << " on the picture. Does it have a hole? " << featVec[i].hasHole;
			cout << " So that's a yes. Its area is: " << featVec[i].area << " It has preimeter: " << featVec[i].perimeter << " and last, elongation: " << featVec[i].elongation << endl;
		}

		//show spatel in blue:
		if (featVec[i].elongation > 6 && featVec[i].area < 6600) {	
			drawContours(contourImg, contours, featVec[i].contourIndex, Scalar(255, 0, 0), 1);
			Spatel spatel1;
			cout << "The spatel is object " << i << " on the picture. Elongation is: " << featVec[i].elongation;
			cout << " and its area is: " << featVec[i].area << " It has preimeter: " << featVec[i].perimeter << " and last, elongation: " << featVec[i].elongation << endl;
		}

		//show knife in purple:
		if (featVec[i].elongation < 6 && featVec[i].area > 6600) {	
			drawContours(contourImg, contours, featVec[i].contourIndex, Scalar(255, 0, 255), 1);
			Knife knife1;
			cout << "The knife is object " << i << " on the picture. The elongation is: " << featVec[i].elongation;
			cout << " and its area is: " << featVec[i].area << " It has preimeter: " << featVec[i].perimeter << " and last, elongation: " << featVec[i].elongation << endl;
		}
	}
	
    //We show the pictures so that we can see the progress that we are making.
	imshow("Img", img);					//Original image
	imshow("thresImg",thresImg);		//Threshold image
	imshow("morphIMG", morphIMG);		//Morphology image
	imshow("contourImg", contourImg);	//Countor image
	

	waitKey(0);
}