#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <limits>
#include <windows.h>
using namespace std;

int safeIntInput(const string &prompt, int min, int max)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (!(cin >> value))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        if (value < min || value > max)
        {
            cout << "Please enter a value between " << min << " and " << max << ".\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return value;
    }
}

float safeFloatInput(const string &prompt, float min, float max)
{
    float value;
    while (true)
    {
        cout << prompt;
        if (!(cin >> value))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        if (value < min || value > max)
        {
            cout << "Please enter a value between " << min << " and " << max << ".\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return value;
    }
}
// animation
void animation(){
	int total = 20;
		for (int i = 0 ; i<=total ; i++){
			cout<<"[";
			for (int j = 0 ; j<i ; j++){
				cout<<"=";
			}
			for(int j = 0 ; j<total-i ; j++){
				cout<<" ";
			}
			cout<<"]"<<(i*5)<<"%"<<"Calculate Your Score\r";
			cout.flush();
			Sleep(120);
		}
}
class MentalHealth
{
private:
    int stresslevel;
    bool unmotivated;
public:
    MentalHealth(int stress, bool unmotivated)
    {
        stresslevel = stress;
        this->unmotivated = unmotivated;
    }
    void displayhealth()
    {
        cout << "Stress Level is : " << stresslevel;
        cout << "\nMotivition is : " << unmotivated << endl;
    }
    int getStressLevel() const { return stresslevel; }
    bool getUnmotivated() const { return unmotivated; }
};
class DailyLog
{
private:
    int studyhours;
    int study_yesterday;
    int sitting_study;
    bool hasactivity;
    int sleephours;
    int mealstake;
    int p_assigment;
    int d_left;
    MentalHealth h1; // use composition here mental health composition
public:
    DailyLog(float studyhours, float study_yesterday,
             float sitting_study, bool hasactivity, int sleephours,
             int mealstake, int p_assigment, int d_left,
             int stresslevel, bool unmotivated) : h1(stresslevel, unmotivated)
    {
        this->studyhours = studyhours;
        this->study_yesterday = study_yesterday;
        this->sitting_study = sitting_study;
        this->hasactivity = hasactivity;
        this->sleephours = sleephours;
        this->p_assigment = p_assigment;
        this->d_left = d_left;
        this->mealstake = mealstake;
    }
    int focuslevel() const
    {
        float focus = 0;
        if (studyhours >= 6)
            focus += 25;
        else if (studyhours >= 4 && studyhours <= 6)
            focus += 16;
        else
            focus += 7;
        if (study_yesterday >= 6)
            focus += 20;
        else if (study_yesterday >= 4 && studyhours <= 6)
            focus += 10;
        if (sleephours >= 8)
            focus += 22;
        else if (sleephours >= 6)
            focus += 12;
        else
            focus += 3;
        if (mealstake >= 3)
            focus += 15;
        else if (mealstake >= 2)
            focus += 10;
        if (hasactivity)
            focus += 10;

        if (sitting_study <= 2)
            focus += 10;
        else if (sitting_study <= 4)
            focus += 5;
        int stress = h1.getStressLevel();
        if (stress <= 3)
            focus += 10;
        else if (stress <= 6)
            focus += 5;
        if (focus > 100)
            focus = 100;
        return focus;
    }
    float getStudyHours() const { 
        return studyhours;}
    float getStudyYesterday() const {
         return study_yesterday; }
    float getSittingStudy() const {
         return sitting_study; }
    bool getHasActivity() const {
         return hasactivity; }
    int getSleepHours() const {
         return sleephours; }
    int getMealsTake() const {
         return mealstake; }
    int getPendingAssignments() const {
         return p_assigment; }
    int getDaysLeft() const {
         return d_left; }
    int getStressLevel() const {
         return h1.getStressLevel(); }
    bool getUnmotivated() const { 
        return h1.getUnmotivated(); }
    void saveToFile(ofstream &file) const
    {
        file << "Study Today: "        << studyhours       << " hours\n"
         << "Study Yesterday: "    << study_yesterday  << " hours\n"
         << "Sitting Study: "      << sitting_study    << " hours\n"
         << "Physical Activity: "  << (hasactivity ? "Yes" : "No") << "\n"
         << "Sleep Hours: "        << sleephours       << " hours\n"
         << "Meals Taken: "        << mealstake        << " meals\n"
         << "Pending Assignments: "<< p_assigment      << "\n"
         << "Days Left For Exam: " << d_left           << " days\n"
         << "Stress Level: "       << h1.getStressLevel() << "/10\n"
         << "Unmotivated: "        << (h1.getUnmotivated() ? "Yes" : "No") << "\n"
         << "---\n";
    }
    bool operator>(const DailyLog &other) const
    {
        return this->focuslevel() > other.focuslevel();
    }
    bool operator<(const DailyLog &other) const
    {
        return this->focuslevel() < other.focuslevel();
    }
    friend void suggestion(DailyLog &g1);
};
class Student
{
protected:
    string s_name;
    string program;
    int semester;
    int age;
    float cgpa;
public:
    Student(string s_name, string program, int semester, int age, float cgpa)
    {
        this->s_name = s_name;
        this->program = program;
        this->semester = semester;
        this->age = age;
        this->cgpa = cgpa;
    }
    virtual void displayStudent()
    {
        cout << "Name of Student : " << s_name;
        cout << "\nProgram is : " << program;
        cout << "\nSemester is : " << semester;
        cout << "\nAge of Student is : " << age;
        cout << "\nCGPA is : " << cgpa << endl;
    }
};
class Academic : public Student
{
protected:
    int assigmentperweek;
    int quizperweek;
    int totalSubject;
    int totalcredit_hours;
    float attendance_per;
public:
    Academic(string s_name, string program, int semester, int age, float cgpa, int assigment, int quiz, int totalsu, int hours, float attendance)
        : Student(s_name, program, semester, age, cgpa)
    {
        try {
            if (totalsu <= 0 || totalsu >= 9) {
                throw runtime_error("Invalid Input !");
            }
        }
        catch (const runtime_error &e) {
            cout << "Error Found : " << e.what();
        }
        this->assigmentperweek = assigment;
        this->quizperweek = quiz;
        this->totalSubject = totalsu;
        this->totalcredit_hours = hours;
        this->attendance_per = attendance;
    }
    void displayStudent() override
    {
        cout << "Total Credit Hours : " << totalcredit_hours;
        cout << "\nTotal Subjects : " << totalSubject;
        cout << "\nTotal Assigments Per Week : " << assigmentperweek;
        cout << "\nTotal Quizes Per Week : " << quizperweek;
        cout << "\nYour Current Attendance Percentage :" << attendance_per << "\n";
    }
};
class BurnOutCalculator 
{
private:
    float riskScore;
    int semester;
    float cgpa;
    float attendance_per;
public:
    BurnOutCalculator(string s_name, string program, int semester, int age, float cgpa, int assigment, int quiz, int totalsu, int hours, float attendance)
        : semester(semester), cgpa(cgpa), attendance_per(attendance)
    {
        riskScore = 0;
    }

    void suggestion(DailyLog &g1) 
    {
        riskScore = 0;
        cout << "\nYour Current Focus on Study : " << g1.focuslevel() << " / 100\n";
        if (g1.focuslevel() >= 80)
            cout << "Excellent Focus On Study \n";
        else if (g1.focuslevel() >= 60)
            cout << "Your Focus On Study is Intermediate \n";
        else if (g1.focuslevel() >= 40)
            cout << "Your Focus on Study is Very Low \n";
        else
            cout << "Your Condition is Critical : \n";
        if (g1.getStudyHours() < 5)
            riskScore += 20;
        if (g1.getStudyYesterday() < 6)
            riskScore += 10;
        if (g1.getSleepHours() < 7)
            riskScore += 15;
        if (g1.getPendingAssignments() >= 2)
            riskScore += 20;
        if (g1.getMealsTake() < 2)
            riskScore += 10;
        if (g1.getDaysLeft() < 20)
            riskScore += 15;
        if (g1.getDaysLeft() < 10)
            riskScore += 10;
        if (g1.getSittingStudy() > 4)
            riskScore += 10;
        if (g1.getStressLevel() > 7)
            riskScore += 15;
        if (attendance_per < 75)
            riskScore += 15;
        // CGPA Logic
        if (semester >= 2)
        {
            if (cgpa < 1.5)
                riskScore += 20; 
            else if (cgpa < 2.0)
                riskScore += 12; 
            else if (cgpa < 2.5)
                riskScore += 6; 
        }
        // high semester more pressure
        if (semester >= 7)
            riskScore += 10;
        else if (semester >= 5)
            riskScore += 5;
      if (riskScore > 100)
            riskScore = 100;
            cout << "Your Risk of Defaulting : " << riskScore << "%\n";
            if (riskScore >= 80)
                cout << "Default Risk : VERY HIGH  You Will Fail If Nothing Changes!\n";
            else if (riskScore >= 60)
                cout << "Default Risk : HIGH       Serious Action Needed!\n";
            else if (riskScore >= 40)
                cout << "Default Risk : MODERATE   Needs Improvement.\n";
            else if (riskScore >= 20)
                cout << "Default Risk : LOW   Stay Consistent.\n";
            else
                cout << "Default Risk : SAFE     Great Job!\n";
        
        cout << "Take These Steps To Improve Your Condition \n";
        bool found = true;
        if (g1.getSleepHours() < 5)
        {
            found = false;
            cout << "You Study Today " << g1.getSleepHours() << "Study Atleast 6+ hours to gain + " << 20 << " Focus Points \n";
        }
        if (g1.getStudyYesterday() < 6)
        {
            found = false;
            cout << "You Should Try To Be consistent Your Yesterday Studay was just " << g1.getStudyYesterday()
                 << " hours, Be consistentif you want to gain +" << 10 << "Focus Points \n";
        }
        if (g1.getSleepHours() < 7)
        {
            found = false;
            cout << "  You slept only " << g1.getSleepHours() << " hrs.\n";
            cout << "   Sleep 8 hours to charge your mind. Reduce risk by -" << 15 << " points.\n";
        }
        if (g1.getPendingAssignments() >= 2)
        {
            found = false;
            cout << " You have " << g1.getPendingAssignments() << " pending assignments.\n";
            cout << " Complete them today. Reduce risk by -20 points.\n";
        }

        if (g1.getMealsTake() < 2)
        {
            found = false;
            cout << "  You Skip Meals and  only ate " << g1.getMealsTake() << " meals today.\n";
            cout << "    Eat 3 meals daily. Brain needs fuel. Gain +" << 10 << " focus points.\n";
        }
        if (g1.getDaysLeft() < 20)
        {
            found = false;
            cout << " Only " << g1.getDaysLeft() << " days left For Your Exams !\n";
            cout << "   Increase daily study hours urgently.\n";
        }
        if (g1.getSittingStudy() > 4)
        {
            found = false;
            cout << " You studied " << g1.getSittingStudy() << " hours in one sitting.\n";
            cout << "   Break study into shorter sessions to avoid burnout. Reduce risk by -10 points.\n";
        }
        if (g1.getStressLevel() > 7)
        {
            found = false;
            cout << " Your stress level is " << g1.getStressLevel() << "/10.\n";
            cout << "   Practice relaxation techniques like deep breathing or meditation. Reduce risk by -15 points.\n";
        }

        if (found)
        {
            cout << "Everything looks good! Maintain this routine.\n";
            cout << "Tip: Use Pomodoro technique to stay sharp.\n";
        }

        // ── Final Verdict ─────────────────────────────
        cout << "\n--- Final Verdict ---\n";
        if (riskScore >= 60 || g1.focuslevel() < 40)
        {
            cout << "You Are Heading Towards DEFAULT.\n";
            cout << "Immediate Action Required!\n";
        }
        else if (riskScore >= 40 || g1.focuslevel() < 60)
        {
            cout << "You Are At Risk. Improve Your Habits Now.\n";
        }
        else
        {
            cout << "You Are On Track. Keep Going!\n";
        }
    }
    float getRiskScore() const
    {
        return riskScore;
    }
};
void saveLogToFile(const string &filename, DailyLog &d)
{
    ofstream file(filename, ios::app);
    if (!file.is_open())
    {
        cout << "Could not open file to save log.\n";
        return;
    }
    d.saveToFile(file);
    file.close();
    cout << "Today log saved successfully!\n";
}

void displayWeeklyLogs(const string &filename)
{
    ifstream file(filename);
    if (!file.is_open())
    {
        cout << "No previous logs found. Starting fresh log.\n";
        return;
    }

    cout << "\n========== Your Last 7 Days Logs ==========\n";
    cout << left
         << setw(6) << "Day"
         << setw(8) << "Study"
         << setw(10) << "Yest.St"
         << setw(8) << "Sit.Hr"
         << setw(8) << "Activ"
         << setw(8) << "Sleep"
         << setw(8) << "Meals"
         << setw(10) << "Pending"
         << setw(8) << "DaysLft"
         << setw(8) << "Stress"
         << "\n";

    float studyhours, study_yesterday, sitting_study;
    bool hasactivity, unmotivated;
    int sleephours, mealstake, p_assigment, d_left, stresslevel;
    int daycount = 0;

    // store logs to find best and worst day using operator overloading
    DailyLog *logs[7] = {nullptr};

    while (file >> studyhours >> study_yesterday >> sitting_study >> hasactivity >> sleephours >> mealstake >> p_assigment >> d_left >> stresslevel >> unmotivated && daycount < 7)
    {
        DailyLog *temp = new DailyLog(studyhours, study_yesterday, sitting_study,
                                      hasactivity, sleephours, mealstake,
                                      p_assigment, d_left, stresslevel, unmotivated);
        logs[daycount] = temp;

        cout << left
             << setw(6) << (daycount + 1)
             << setw(8) << studyhours
             << setw(10) << study_yesterday
             << setw(8) << sitting_study
             << setw(8) << (hasactivity ? "Yes" : "No")
             << setw(8) << sleephours
             << setw(8) << mealstake
             << setw(10) << p_assigment
             << setw(8) << d_left
             << setw(8) << stresslevel
             << "\n";
        daycount++;
    }
    file.close();

    if (daycount == 0)
    {
        cout << "No logs found in file.\n";
        return;
    }

    // Use operator overloading to find best and worst day
    int bestDay = 0, worstDay = 0;
    for (int i = 1; i < daycount; i++)
    {
        if (*logs[i] > *logs[bestDay])
            bestDay = i;
        if (*logs[i] < *logs[worstDay])
            worstDay = i;
    }
    cout << "\nYour Best  Day this week was Day " << (bestDay + 1)
         << " with Focus Level : " << logs[bestDay]->focuslevel() << "/100\n";
    cout << "Your Worst Day this week was Day " << (worstDay + 1)
         << " with Focus Level : " << logs[worstDay]->focuslevel() << "/100\n";

    for (int i = 0; i < daycount; i++)
        delete logs[i];// memory free here 
}
int main(){
 string s_name, program;
    cout << "Enter the Name of Student : ";
    getline(cin, s_name);
    cout << "Enter the Program of Student : ";
    getline(cin, program);
    int semester = safeIntInput("Enter the Current Semester (1-8) : ", 1, 8);
    int age = safeIntInput("Enter the Age of Student : ", 16, 60);

    float cgpa = 0.0f;
    if (semester == 1)
    {
        cout << "Semester 1 student — CGPA will be set to 0.0\n";
        cgpa = 0.0f;
    }
    else
    {
        cgpa = safeFloatInput("Enter Your CGPA (0.0 - 4.0) : ", 0.0f, 4.0f);
    }

    // Daily Log inputs
    cout << "\n--- Daily Routine ---\n";
    float study_yesterday = safeFloatInput("How Many Hours You Studied Yesterday : ", 0, 24);
    float studyhours = safeFloatInput("How Many Hours You Studied Today : ", 0, 24);
    float sitting_study = safeFloatInput("How Many Hours You Study in One Sitting : ", 0, 12);
    int sleephours = safeIntInput("How Many Hours Do You Sleep Normally : ", 0, 24);
    int mealstake = safeIntInput("How Many Meals Did You Take Today : ", 0, 10);
    int p_assigment = safeIntInput("How Many Assignments are Pending : ", 0, 50);
    int d_left = safeIntInput("How Many Days Left For Your Exams : ", 0, 365);
    int stresslevel = safeIntInput("Enter Your Stress Level (1-10) : ", 1, 10);
    bool hasactivity, unmotivate;
    cout << "Did You Do Any Physical Activity (1 for Yes / 0 for No) : ";
    cin >> hasactivity;
    cout << "Today You Feel Unmotivated (1 for Yes / 0 for No) : ";
    cin >> unmotivate;
    // Academic inputs
    // here i set range of inputs ok
    cout << "\n--- Academic Info ---\n";
    int totalSubject = safeIntInput("Enter Total Subjects : ", 1, 20);
    int totalcredit_hours = safeIntInput("Enter Total Credit Hours : ", 1, 30);
    int assigmentperweek = safeIntInput("Enter Assignments Per Week Normally : ", 0, 20);
    int quizperweek = safeIntInput("Enter Quizes Per Week Normally : ", 0, 10);
    float attendance = safeFloatInput("Enter Your Attendance Percentage (0-100) : ", 0, 100);
    // Create DailyLog and Academic record
    DailyLog *d = new DailyLog(studyhours, study_yesterday, sitting_study,
                               hasactivity, sleephours, mealstake,
                               p_assigment, d_left, stresslevel, unmotivate);
    Academic *acad = new Academic(s_name, program, semester, age, cgpa,
                                  assigmentperweek, quizperweek, totalSubject,
                                  totalcredit_hours, attendance);
    animation();
    cout << "\n--- Today Summary ---\n";
    cout << "Today You Studied : " << d->getStudyHours() << " hrs\n";
    cout << "Yesterday You Studied : " << d->getStudyYesterday() << " hrs\n";
    cout << "Study in One Sitting : " << d->getSittingStudy() << " hrs\n";
    cout << "Physical Activity Today : " << (d->getHasActivity() ? "Yes" : "No") << "\n";
    cout << "Today You Slept : " << d->getSleepHours() << " hrs\n";
    cout << "Today You Took : " << d->getMealsTake() << " meals\n";
    cout << "Assignments Pending : " << d->getPendingAssignments() << "\n";
    cout << "Days Left For Exams : " << d->getDaysLeft() << "\n";
    cout << "Your Focus Level is : " << d->focuslevel() << " / 100\n";
    cout << "Your Stress Level is : " << d->getStressLevel() << " / 10\n";
    acad->displayStudent();
    BurnOutCalculator *buc = new BurnOutCalculator(s_name, program, semester, age, cgpa,
                                assigmentperweek, quizperweek, totalSubject,
                                totalcredit_hours, attendance);
    cout << "\n========== Burnout Analysis ==========\n";
    buc->suggestion(*d);
    // Save today log to file
    saveLogToFile("student_logs.txt", *d);
    delete d;
    delete acad;
    delete buc;
    return 0;
}