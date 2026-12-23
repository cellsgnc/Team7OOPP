// Can Karaoğlu / 23.12.2026
#include <iostream>
#include "Project.h"

using namespace std;

Project::Project(double bonusLimit_){
    bonusLimit = bonusLimit_;

}
    
double Project::getMaxScore() const
{

}

double Project::contribution(double score) const
{
    return getWeight() * score / 100;
}