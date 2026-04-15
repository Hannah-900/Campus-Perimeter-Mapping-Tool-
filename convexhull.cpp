/**
 * @file convexhull.cpp
 * @description Implementation of methods used for computing convex hull using
 *              Graham scan algorithm
 *              https://en.wikipedia.org/wiki/Graham_scan
 *
 * @author      CPSC 221: Basic Algorithms and Data Structures
 *
 * THIS FILE MUST BE SUBMITTED
**/

#include "convexhull.h"
#include <iostream>

/***************************************************
* IF YOU WISH TO DEFINE YOUR OWN CUSTOM FUNCTIONS, *
* ADD THEM HERE                                    *
***************************************************/
pair<double, double> FindMinYCoordinate(vector<pair<double, double>>& v) {
    pair<double, double> min = v[0];
   for (size_t i = 1; i< v.size(); i++) {
        if (v[i].second < min.second) {
            min =v[i];
        } else if (v[i].second == min.second) {
            if (v[i].first < min.first) min = v[i];
        }
   }
   return min;
}

//helper to check for collinearity
bool Linear(pair<double, double> a, pair<double, double> b, pair<double, double> c) {
    double det = (((b.first - a.first) * (c.second - a.second)) - ((c.first - a.first) * (b.second - a.second)));

    
    return det == 0;

}

double Distance(pair<double, double> a, pair<double, double> b) {
    return sqrt(((b.first - a.first) * (b.first - a.first)) + ((b.second - a.second) *(b.second - a.second)));

}


/**
 * Uses a sorting algorithm of your choice(must be fully implemented by you)
 * to sort the points in v to satisfy the following criteria:
 * 1. v[0] must contain the point with the smallest y-coordinate.
 *      If multiple points have the same smallest y-coordinate, v[0]
 *      must contain the one among those with the smallest x-coordinate.
 * 2. The remaining indices i contain the points, sorted in increasing order
 *      by the angle that the point forms with v[0] and the x-axis. THat is,
 * 	one of the legs of the angle is represened by the line through v[0] and
 *	v[i], and the other is the x-axis.
 * NOTE: "smallest" y-coordinate is actually closest to the TOP of a PNG image.
**/
void SortByAngle(vector<pair<double, double>>& v) {
	/* Add your code below */
    // bubble sort
    if (v.size() <=1) {
        return;
    }

    pair<double, double> min = FindMinYCoordinate(v);
    int n = v.size();
    vector<double> angle(n); 
    int minIndex = -1;
    for (int i = 0; i<n ; i++) {
        if (v[i].first == min.first && v[i].second == min.second ) {
            minIndex = i;
        }
    }
    // make sure v[0] is min
    if (v[0] != min) {
        pair<double, double> tmp = v[0];
        v[0] = min;
        v[minIndex] = tmp;
    }

    // ta hint: use cosine for angles
    for (int i = 0; i < n; i++) {
        double deltaX = v[i].first - min.first;
        double deltaY = v[i].second - min.second;
        double slope = sqrt(deltaX * deltaX + deltaY * deltaY); 
        angle[i] = deltaX / slope; // cosine for polar angle
        
    }

    //sort by angle : sort cosine in descending order (because larger angle smaller cosine value)
    pair<double, double> t;
    double temp;
    for (int i=n-1; i>0; i--) {
        for (int j=i-1; j>=0; j--) {
            if (angle[i] > angle[j]) { 
                t = v[i];
                v[i] = v[j];
                v[j] = t;

                temp = angle[i];
                angle[i] = angle[j];
                angle[j] = temp;
            } else if (angle[i] == angle[j]) {
                //sort by distance
                if (Distance(min, v[i]) > Distance(min, v[j])) {
                    t = v[i];
                    v[i] = v[j];
                    v[j] = t;

                    temp = angle[i];
                    angle[i] = angle[j];
                    angle[j] = temp;
                }


            }
        }
    }
	
}

/**
 * Determines whether a path from p1 to p2 to p3 describes a counterclockwise turn
**/
bool CCW(pair<double, double> p1, pair<double, double> p2, pair<double, double> p3) {
	/* Replace the line below with your code */
    //watch 4:02 : https://www.youtube.com/watch?v=eu6i7WJeinw&t=98s
    //watch 3:56 : https://www.youtube.com/watch?v=B2AJoQSZf4M
    double det = ((p2.first - p1.first) * (p3.second - p1.second)) - ((p3.first - p1.first) * (p2.second - p1.second));


	return det > 0; // REPLACE THIS STUB
}

/**
 * Returns a vector of points representing the convex hull of v
 * if c is the vector representing the convex hull, then c[k], c[k+1]
 * is an edge in the convex hull, for all k in 0 to n-1, where n is the
 * number of points in the hull. c[n-1],c[0] is also an edge in the hull.
 * Note that only the endpoints of a colinear sequence will belong in the hull.
 * The returned vector should be a subset of v
 * Input: v - a vector of points in arbitrary order
**/
vector<pair<double, double>> GetConvexHull(vector<pair<double, double>>& v) {
	vector<pair<double, double>> hull;

	/* Add your code below */
    //use stack
    size_t n = v.size();
    if (n < 3) { 
        return v;  
    }

    auto min = FindMinYCoordinate(v);

    SortByAngle(v);

    Stack<pair<double, double>> s;
    s.Add(v[0]);
    s.Add(v[1]);

    // reference: https://en.wikipedia.org/wiki/Graham_scan pseudocode
    // as well as this video : https://www.youtube.com/watch?v=B2AJoQSZf4M
    // as well as this phase 2 graph: https://www.geeksforgeeks.org/convex-hull-using-graham-scan/
    for (size_t i = 2; i<n ; i++) {
        auto next = v[i];
        auto curr= s.Remove(); 
        auto prev = s.Peek();   

        while(s.Size() >= 2  && !CCW(prev, curr, next)) {
            curr = s.Remove(); // delete the points in stack that creates a clockwise turn
            prev = s.Peek();
        }
        // counter clockwise add curr and next into the stack
        s.Add(curr); 
        s.Add(next);
    }
    
    auto curr = s.Remove();
    auto prev = s.Peek();
    auto next = min;

    if (CCW(prev, curr, next)) {
        s.Add(curr);
    }
    
    //my stack looks sth like this (ie. bottom -> top : v[0], v[4], v[6], v[10])
    //need to reverse
    Stack<pair<double, double>> s_reverse;
    //add all element into the reverse stakc (ie. bottom -> top : v[10], v[6], v[4], v[0])
    while (!s.IsEmpty()) {
        s_reverse.Add(s.Remove());
    }

    //put them back to the vector
    hull.clear(); // clean the items in the vector first
    while(!s_reverse.IsEmpty()) {
        hull.push_back(s_reverse.Remove());
    }

    return hull;

 
}
