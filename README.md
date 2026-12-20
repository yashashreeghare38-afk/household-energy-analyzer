# Household Energy Consumption Analyzer

## Project Overview

The **Household Energy Consumption Analyzer** is a C-based application designed to calculate and analyze household electricity consumption. It helps users manage appliance records, calculate energy usage, estimate monthly electricity bills using tariff slabs, and generate detailed energy consumption reports.

The project demonstrates the practical implementation of C programming concepts, modular programming, file handling, input validation, and unit testing using Google Test.

## Features

- **Appliance Management:** Add, view, and manage household electrical appliances.
- **Energy Consumption Calculation:** Calculate electricity consumption in kilowatt-hours (kWh).
- **Electricity Bill Estimation:** Estimate monthly electricity bills using predefined tariff slabs.
- **File Handling:** Store and retrieve appliance records using files.
- **Input Validation:** Validate user inputs to prevent invalid entries.
- **Energy Reports:** Generate detailed reports of household electricity consumption.
- **Unit Testing:** Test individual modules using Google Test.

## Technologies Used

- C Programming
- C++ (Google Test framework)
- GCC Compiler
- GNU Make
- Google Test
- Git and GitHub

## Project Structure

```text
household-energy-analyzer/
│
├── src/
│   ├── main.c
│   ├── appliance.c
│   ├── tariff.c
│   ├── validation.c
│   ├── file_handler.c
│   └── report.c
│
├── include/
│   ├── appliance.h
│   ├── config.h
│   ├── tariff.h
│   ├── validation.h
│   ├── file_handler.h
│   └── report.h
│
├── test/
│   ├── test_appliance.cpp
│   ├── test_tariff.cpp
│   ├── test_validation.cpp
│   ├── test_file_handler.cpp
│   └── test_report.cpp
│
├── data/
│   ├── appliances.txt
│   ├── sample_data.txt
│   └── report.txt
│
├── makefile
├── .gitignore
└── README.md
```

## Installation and Execution

### 1. Clone the Repository

```bash
git clone https://github.com/yashashreeghare38-afk/household-energy-analyzer.git
```

### 2. Navigate to the Project Directory

```bash
cd household-energy-analyzer
```

### 3. Compile the Project

```bash
make
```

### 4. Run the Application

```bash
make run
```

### 5. Run Unit Tests

```bash
make test
```

### 6. Clean Build Files

```bash
make clean
```

**Note:** GCC, GNU Make, and Google Test must be installed and configured before building and testing the project.

## Testing

The project uses the Google Test framework to verify the functionality of different modules.

The test cases cover:

- Appliance management
- Electricity tariff calculations
- Input validation
- File handling
- Energy consumption reports

Run the following command to execute the test cases:

```bash
make test
```

## Learning Outcomes

Through this project, the following concepts were implemented and practiced:

- Modular programming using C.
- Structures, functions, and arrays.
- File handling operations.
- Dynamic management of appliance records.
- Input validation and error handling.
- Makefile-based compilation.
- Unit testing using Google Test.
- Version control using Git and GitHub.

## Author

**Yashashree Ghare**

ENTC Engineering Student

## GitHub Repository

[Household Energy Consumption Analyzer](https://github.com/yashashreeghare38-afk/household-energy-analyzer)

---

*This project was developed as a practical application of programming concepts for household electricity consumption analysis.*
