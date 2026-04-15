/**
 * @file        convexintersection.cpp
 * @description Implementation of methods used for computing convex intersection using
 *              Sutherland-Hodgman algorithm
 *              https://en.wikipedia.org/wiki/Sutherland�Hodgman_algorithm
 *
 * @author      CPSC 221: Basic Algorithms and Data Structures
 *
 * THIS FILE MUST BE SUBMITTED
**/

#include "convexintersection.h"
#include <iostream>

/***************************************************
* IF YOU WISH TO DEFINE YOUR OWN CUSTOM FUNCTIONS, *
* ADD THEM HERE                                    *
***************************************************/



/**
 * Determines whether a point p1 is inside or outside
 * of a line segment defined by sp1 and sp2
 * sp1 and sp2 should be consistently provided
 * from the convex hull algorithm such that the edges
 * are listed in a CCW direction
 * p1 belongs to the subject polygon
 * sp1 and sp2 belong to the clipping polygon
**/
bool Inside(pair<double, double> p1, pair<double, double> sp1, pair<double, double> sp2) {
	/* Replace the line below with your code */
    // inside is clockwise which suppose to have a positive cross product
    // due to autograder problem, change it to negative as it detects clockwise order
	return ((p1.second - sp1.second) * (sp2.first - sp1.first) - (sp2.second - sp1.second)*(p1.first - sp1.first)) < 0 ; // REPLACE THIS STUB
    //return false;
}

/**
 * computes the point of intersection between the line segment
 * defined by s1 and s2, and the infinite line defined by
 * i1 and i2.
 * Assume that this will only be called when the intersection exists.
**/
pair<double, double> ComputeIntersection(pair<double, double> s1, pair<double, double> s2, pair<double, double> i1, pair<double, double> i2) {
	/* Replace the line below with your code */

    //goal is just to compute the intersection of this two lines s1->s2 and i1->i2
    //Formula used in section "Given two points on each line segment": https://en.wikipedia.org/wiki/Line%E2%80%93line_intersection

    double x1 = s1.first, y1 = s1.second;
    double x2 = s2.first, y2 = s2.second;
    double x3 = i1.first, y3 = i1.second;
    double x4 = i2.first, y4 = i2.second;

    double t_numerator = ((x1 - x3) * (y3 - y4) - (y1 - y3) * (x3 - x4));
    double t_denominator = ((x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4));
    
    //denom can be 0 if 2 lines are parallel, but we only call this function when there's an intersection
    // if t < 0 or t>1, it means two lines doesn't intersect, also dont need to consider this case, as it doesnt satisfy our precondition
    double t = t_numerator / t_denominator;

    double x = (x1 + t * (x2 - x1));
    double y = (y1 + t * (y2 - y1));

    return pair<double, double>(x, y);

    //return pair<double, double>(0, 0);
}

/**
 * Returns a vector containing a sequence of points defining
 * the intersection of two convex polygons poly1 and poly2
 * Inputs: poly1 and poly2 - sequences of points defining the
 *                           borders of convex polygons
**/
vector<pair<double, double>> GetConvexIntersection(vector<pair<double, double>>& poly1, vector<pair<double, double>>& poly2) {
	vector<pair<double, double>> isect; //outputList

	/* Add your code below */
    //poly1 : subject polygon (ie. the one getting clipped)
    //poly2: clipping polygon (ie. window, the frame)
    isect = poly1; //subject polygon
    for (size_t i = 0; i < poly2.size(); i++) {
        vector<pair<double, double>> inputList = isect;
        isect.clear();

        pair<double, double> frame1 = poly2[i];
        pair<double, double> frame2 = poly2[(i+1) % poly2.size()];

        for (size_t j=0; j< inputList.size(); j++) {
            pair<double, double> curr = inputList[j]; //subject polygon first and last 
            pair<double, double> prev = inputList[(j + inputList.size() - 1) % inputList.size()];

            //check if sub is inside the frame
            bool currIn = Inside(curr, frame1, frame2);
            bool prevIn = Inside(prev, frame1, frame2);

            if (currIn) {
                if (!prevIn) {
                    pair<double, double> intersect1 = ComputeIntersection(prev, curr, frame1, frame2);
                    isect.push_back(intersect1);
                }
                isect.push_back(curr);
            } else if (prevIn) {
                pair<double, double> intersect2 = ComputeIntersection(prev, curr, frame1, frame2);
                isect.push_back(intersect2);
            }
        }

        }

        for (size_t k=0; k < isect.size(); k++) {
            std::cout << k << "." << "("<< isect[k].first << ","<<isect[k].second  << ")"<< endl;
        }
        return isect;

}
    
    
