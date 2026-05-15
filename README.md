🍳 Fancy Recipe CLI

A feature-rich, terminal-based Recipe Management System written in C. This application provides a fully interactive Command Line Interface (CLI) enhanced with ANSI color codes and ASCII art, offering a dynamic experience for both recipe creators and everyday users.

🌟 Key Features

The application is divided into two main roles with distinct privileges:

🧑‍🍳 Creator Mode
Designed for recipe contributors to manage the database.
* **Add Recipes:** Categorize new recipes into `Appetizer`, `Maincourse`, or `Dessert`.
* **Detailed Input:** Store comprehensive data including dish name, origin (Asian, Eastern, Western), ingredients, utensils, step-by-step instructions, cooking time, and calorie count.
* **Modify Database:** Edit existing recipes or delete outdated ones.
* **Persistent Storage:** All data is automatically saved and updated via File I/O to `fancyrecipe.txt`.

🍽️ User Mode
Designed for everyday users to browse and discover recipes.
* **Browse by Category:** Filter recipes specifically by Appetizer, Maincourse, or Dessert.
* **Advanced Search:** Find recipes by main ingredients, origin, or specific creator.
* **Smart Sorting:** Sort and search recipes based on **Calories** (least/most) or **Cooking Time** (fastest/longest).
* **Recipe Recommendations:** Get a randomized list of up to 5 recipe suggestions using a built-in randomizer function.

💻 Technical Highlights

This project demonstrates several core Computer Science and programming concepts:
* **Structs & Arrays:** Utilized `typedef struct` to encapsulate complex recipe data and arrays to manage the recipe list in memory.
* **File I/O Operations:** Implemented `fopen`, `fprintf`, and `fscanf` for persistent data storage, parsing data separated by semicolons (`;`).
* **String Manipulation:** Heavy use of `string.h` functions (`strtok`, `strstr`, `strcpy`) to process multi-line inputs and perform case-insensitive text searches.
* **Sorting Algorithms:** Applied Bubble Sort logic to organize recipes dynamically based on user-selected criteria (calories and time).
* **UI/UX in Terminal:** Integrated ANSI escape codes to create a vibrant, color-coded interface (e.g., neon blue, pistachio green, magenta) alongside custom ASCII typography.

