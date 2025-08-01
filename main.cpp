#include "imgui.h"
#include <GLFW/glfw3.h>
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"
#include "core/questionBank.h"
#include "core/results.h"
#include <iostream>
#include <vector> 
#include <memory>
#include <string>
#include <stdexcept>


int main() {

    static int current = 0;
    static int selected = -1;
    static int score = 0;
    static bool showScores = false;
    Results results; //result object to hold our results

    results.loadFromFile("../scores.txt"); //Loading previous scores when app starts

    //enumerated var, QuizState, tracks user input
    enum QuizState { SELECT_SET, SELECT_DERIVED, IN_QUIZ, QUIZ_DONE };
    static QuizState quizState = SELECT_SET;
    static std::string selectedSet;
    static std::string parentSet;

    
    QuestionBank qb;

    // Initialize GLFW
    if (!glfwInit()) return 1;

    // Create window
    GLFWwindow* window = glfwCreateWindow(1280, 720, "Quiz App", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);

    // Initialize ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    // Main loop
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        // Start ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        // Set window size
        ImVec2 window_size(800, 600);
        ImGui::SetNextWindowSize(window_size, ImGuiCond_Always);

        // Center the window on the screen
        ImVec2 display_size = ImGui::GetIO().DisplaySize;
        ImVec2 window_pos = ImVec2(
            (display_size.x - window_size.x) * 0.5f,
            (display_size.y - window_size.y) * 0.5f
        );
        ImGui::SetNextWindowPos(window_pos, ImGuiCond_Always);

ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoMove 
                              | ImGuiWindowFlags_NoResize 
                              | ImGuiWindowFlags_NoCollapse 
                              | ImGuiWindowFlags_NoTitleBar 
                              | ImGuiWindowFlags_NoSavedSettings;
                              

        ImGui::Begin("Quiz App", nullptr, window_flags);

        if (quizState == SELECT_SET) {
            ImGui::Text("Select a question set:");
            if (ImGui::Button("Set 1")) {
                parentSet = "Set 1";
                quizState = SELECT_DERIVED;
            }
            if (ImGui::Button("Set 2")) {
                parentSet = "Set 2";
                quizState = SELECT_DERIVED;
            }                           
            if (ImGui::Button("Show Previous Scores")) {
                showScores = !showScores;
            }
            // Display previous best scores
            if (showScores) {
                ImGui::Text("Previous Scores:");
                ImGui::Text("Set 1 - Set 1: %d", results.getScore("Set 1 - Set 1"));
                ImGui::Text("Set 1 - Set 2: %d", results.getScore("Set 1 - Set 2"));
                ImGui::Text("Set 1 - Set 3: %d", results.getScore("Set 1 - Set 3"));
                ImGui::Text("Set 1 - Set 4: %d", results.getScore("Set 1 - Set 4"));
                ImGui::Text("Set 2 - Set 1: %d", results.getScore("Set 2 - Set 1"));
                ImGui::Text("Set 2 - Set 2: %d", results.getScore("Set 2 - Set 2"));
                ImGui::Text("Set 2 - Set 3: %d", results.getScore("Set 2 - Set 3"));
                ImGui::Text("Set 2 - Set 4: %d", results.getScore("Set 2 - Set 4"));    
            }
        } else if (quizState == IN_QUIZ) {
            ImGui::Text("Current Set: %s", selectedSet.c_str());
            if (ImGui::Button("Back to Selection")) {
                quizState = SELECT_SET;
                current = 0;
                score = 0;
                selected = -1;
            }

            const auto& questions = qb.getQuestions();
            if (!questions.empty() && current < questions.size()) {
                auto mcq = dynamic_cast<MultChoiceQuestion*>(questions[current].get());
                if (mcq) {
                    ImGui::Text("%s", mcq->getQuestion().c_str());
                    const auto& choices = mcq->getChoices();
                    for (int i = 0; i < choices.size(); ++i) {
                        ImGui::RadioButton(choices[i].c_str(), &selected, i);
                    }
                    if (ImGui::Button("Next")) {
                        if (mcq->isCorrect(selected)) {
                            score++;
                        }
                        current++;
                        if (current >= questions.size()) {
                            quizState = QUIZ_DONE;
                        } else {
                            selected = -1;
                        }
                    }
                }
            }
        }else if (quizState == SELECT_DERIVED) {
            ImGui::Text("Choose a derived set for %s:", parentSet.c_str());
            if (parentSet == "Set 1") {
                if (ImGui::Button("Set 1")) {
                    selectedSet = "Set 1";
                    qb.clear();
                    qb.loadFromFile("../data/subjects/intro-c++/set1/x9.txt");
                    quizState = IN_QUIZ;
                    current = 0;
                    score = 0;
                    selected = -1;
                }
                if (ImGui::Button("Set 2")) {
                    selectedSet = "Set 2";
                    qb.clear();
                    qb.loadFromFile("../data/subjects/intro-c++/set1/x10.txt");
                    quizState = IN_QUIZ;
                    current = 0;
                    score = 0;
                    selected = -1;
                    selected = -1;
                }
                if (ImGui::Button("Set 3")) {
                    selectedSet = "Set 3";
                    qb.clear();
                    qb.loadFromFile("../data/subjects/intro-c++/set1/x11.txt");
                    quizState = IN_QUIZ;
                    current = 0;
                    score = 0;
                    selected = -1;
                }
                if (ImGui::Button("Set 4")) {
                    selectedSet = "Set 4";
                    qb.clear();
                    qb.loadFromFile("../data/subjects/intro-c++/set1/x12.txt");
                    quizState = IN_QUIZ;
                    current = 0;
                    score = 0;
                    selected = -1;
                }
            }
            if (parentSet == "Set 2") {
                if (ImGui::Button("Set 1")) {
                    selectedSet = "Set 1";
                    qb.clear();
                    qb.loadFromFile("../data/subjects/intro-c++/set2/x17.txt");
                    quizState = IN_QUIZ;
                    current = 0;
                    score = 0;
                    selected = -1;
                }
                if (ImGui::Button("Set 2")) {
                    selectedSet = "Set 2";
                    qb.clear();
                    qb.loadFromFile("../data/subjects/intro-c++/set2/x18.txt");
                    quizState = IN_QUIZ;
                    current = 0;
                    score = 0;
                    selected = -1;
                }
                if (ImGui::Button("Set 3")) {
                    selectedSet = "Set 3";
                    qb.clear();
                    qb.loadFromFile("../data/subjects/intro-c++/set2/x19.txt");
                    quizState = IN_QUIZ;
                    current = 0;
                    score = 0;
                    selected = -1;
                }
                if (ImGui::Button("Set 4")) {
                    selectedSet = "Set 4";
                    qb.clear();
                    qb.loadFromFile("../data/subjects/intro-c++/set2/x20.txt");
                    quizState = IN_QUIZ;
                    current = 0;
                    score = 0;
                    selected = -1;
                }
            }
            if (ImGui::Button("Back")) {
                quizState = SELECT_SET;
            }
        
        }else if (quizState == QUIZ_DONE) {
            //Saving score for current set of q's open, 
            std::string scoreKey = parentSet + " - " + selectedSet; //saving the score
            int prevScore = results.getScore(scoreKey); //getting the previous score for this set 
            results.setScore(scoreKey, score); //writing the score to "scores.txt" or filename on this line
            results.saveToFile("../scores.txt");

            ImGui::Text("Quiz Completed! Your score: %d", score);
            ImGui::Text("Previous best score for this set: %d", prevScore);
            if (ImGui::Button("Restart Quiz")) {
                quizState = SELECT_SET;
                current = 0;
                score = 0;
                selected = -1;
            }
        } else {
            ImGui::Text("Error: Invalid quiz state.");
        }

        ImGui::End();

        // Rendering
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

    // Cleanup
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwTerminate();
    return 0;
}