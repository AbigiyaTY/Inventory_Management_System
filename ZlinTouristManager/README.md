<a name="readme-top"></a>

<div align="center">
  <h1>Zlín Tourism Management System</h1>
  <p><strong>A Qt 6 desktop application for managing local tour packages, tourists, and tour bookings in Zlín, Czech Republic.</strong></p>
  <p>
    <img alt="C++" src="https://img.shields.io/badge/C++-17-blue?logo=cplusplus" />
    <img alt="Qt" src="https://img.shields.io/badge/Qt-6.5%2B-41CD52?logo=qt" />
    <img alt="CMake" src="https://img.shields.io/badge/CMake-3.19%2B-064F8C?logo=cmake" />
    <img alt="Storage" src="https://img.shields.io/badge/Storage-JSON-orange?logo=json" />
  </p>
</div>


## 📖 About the Project <a name="about-project"></a>

**Zlín Tourism Management System** is a desktop application developed in C++ with Qt 6. It is designed to help an administrator manage tourism packages based on attractions and experiences in Zlín, Czech Republic, register tourists, and maintain their tour bookings.

The application demonstrates common desktop application concepts, including a multi-window Qt Widgets interface, reusable `QAction` commands, keyboard shortcuts, input validation, table-based searching, and persistent file storage using JSON.

![Home page](image.png)

### 🛠 Built With <a name="built-with"></a>

#### Tech Stack <a name="tech-stack"></a>

| Technology | Purpose |
|---|---|
| [C++17](https://en.cppreference.com/w/cpp/17) | Main application programming language |
| [Qt 6 Widgets](https://doc.qt.io/qt-6/qtwidgets-index.html) | Desktop windows, dialogs, tables, buttons, menus, and toolbars |
| [Qt Core](https://doc.qt.io/qt-6/qtcore-index.html) | Core application functionality and JSON support |
| [Qt Designer](https://doc.qt.io/qt-6/qtdesigner-manual.html) | Designing the `.ui` interface files |
| [CMake](https://cmake.org/) | Project configuration and build system |
| JSON | Local storage format for packages and tourist bookings |

The application uses Qt's JSON classes (`QJsonDocument`, `QJsonObject`, and `QJsonArray`) and file classes (`QFile` and `QSaveFile`) for data persistence. It does **not** require SQLite, Qt SQL, a database server, or a network connection to manage local records.

#### Project Structure

```text
ZlinTouristManager/
├── CMakeLists.txt
├── main.cpp
├── mainwindow.h / mainwindow.cpp / mainwindow.ui
├── addpackage.h / addpackage.cpp / addpackage.ui
├── registertourist.h / registertourist.cpp / registertourist.ui
├── findpackage.h / findpackage.cpp / findpackage.ui
├── findtourist.h / findtourist.cpp / findtourist.ui
├── datastore.h / datastore.cpp
├── resources.qrc
├── pamatniktomasebati.jpg
└── data/
    └── data.json
```

#### Key Features <a name="key-features"></a>

**1. Zlín tourism dashboard**

- A home screen branded for the Zlín Tourism Management System.
- Summary counters for tour packages, registered tourist records, and confirmed bookings.
- Shortcuts from the dashboard to the main package and tourist workflows.
- A background image embedded through the Qt resource system.

**2. Tour package management**

- Add, search, view, edit, and delete tour packages.
- Search package names, categories, descriptions, attractions, and meeting points.
- Filter packages by category.
- Store the package name, category, description, attractions, duration, sample price in CZK, and meeting point.
- Prevent deletion of a package while tourist booking records still refer to it.
- Check for duplicate package names.

**3. Tourist and booking management**

- Register a tourist and assign a Zlín tour package.
- Store first name, middle name, last name, passport/ID number, contact number, and address/country.
- Record a visit date and a booking status (`Confirmed` or `Cancelled`).
- Search tourist records by name, package, or passport/ID number.
- Filter records by booking status.
- View, edit, and delete tourist/booking records.
- Cancel a booking while keeping the tourist record.

**4. Actions, menus, and keyboard shortcuts**

The main window provides File, Actions, and Help menus, as well as a Quick Actions toolbar. The same application commands are connected to the menu, toolbar, and dashboard buttons where appropriate.

| Shortcut | Action | Where it works |
|---|---|---|
| `Ctrl+N` | Add Tour Package (main window / Find Packages dialog); Register Tourist (Find Tourists dialog) | Depends on the active window |
| `Ctrl+B` | New Booking / Register Tourist | Main window |
| `Ctrl+R` | Register Tourist | Main window (alternative shortcut) |
| `Ctrl+F` | Find Tour Packages | Main window |
| `Ctrl+T` | Find Tourists / Bookings | Main window |
| `F5` | Refresh data | Main window and search dialogs |
| `Ctrl+E` | Edit selected record | Find Packages and Find Tourists dialogs |
| `Ctrl+I` | View selected record details | Find Packages and Find Tourists dialogs |
| `Ctrl+Shift+Delete` | Delete selected record | Find Packages and Find Tourists dialogs |
| `Ctrl+Shift+C` | Cancel selected booking | Find Tourists dialog |
| `Ctrl+Q` | Exit | Main window |

**5. Search feedback and data export**

- Search results update in a table.
- A status message explains when there are no records or no matching results.
- Search is case-insensitive and supports partial text matches.
- The File menu includes **Export Data as JSON** to save a copy of the current application data.

**6. Example Zlín tour packages**

The starter data includes four illustrative packages based on local places and themes:

- **Baťa Architecture & City Tour** — Baťa Skyscraper (Building 21), Tomáš Baťa Memorial, the former Baťa factory complex, and the Baťa residential district.
- **Zoo Zlín & Lešná Castle Day** — Zoo Zlín, Lešná Castle, and the castle grounds.
- **Zlín Industrial Heritage Walk** — the former Baťa industrial area and related heritage locations.
- **Zlín Green & Culture Walk** — selected green spaces, cultural places, and viewpoints around the city centre.

The included prices and durations are sample values for demonstrating the application. They are not official tour operator prices, admission fees, or published schedules.

<p align="right">(<a href="#readme-top">Back to top</a>)</p>

## 💻 Getting Started <a name="getting-started"></a>

Follow the steps below to build and run the application on a computer with a compatible Qt development environment.

### Prerequisites

You need:

- **Qt 6.5 or later**, including the Qt Widgets and Qt Core modules.
- **Qt Creator** (recommended) with a configured Qt 6 Desktop kit, or another C++ IDE/build environment that supports Qt and CMake.
- **CMake 3.19 or later**.
- A C++17-compatible compiler supported by your selected Qt kit, such as MinGW or MSVC on Windows.

No database software or database server is required.

### Setup

1. Download or clone the project repository.
2. If you cloned it, change into the project directory:

   ```bash
   cd Zlin-Tourism-Management-System
   ```

3. Confirm that the project contains `CMakeLists.txt`, `resources.qrc`, the source files, and the `data/data.json` starter file.

    ```bash
    git clone https://github.com/AbigiyaTY/Zlin-Tourism-Management-System.git
    cd Zlin-Tourism-Management-System
    ```

### Install and Build <a name="install"></a>

#### Recommended: Qt Creator

1. Open **Qt Creator**.
2. Select **File → Open File or Project**.
3. Choose the project's `CMakeLists.txt` file.
4. Select an installed **Qt 6 Desktop kit** that includes a compatible compiler.
5. Configure the project when Qt Creator prompts you.
6. Select **Build → Rebuild Project**.
7. Select **Run** to start `ZlinTouristManager`.


### Usage

When the application starts, the dashboard displays the main management options.

1. **Add a tour package** — create a package and enter its category, description, attractions, duration, sample price, and meeting point.
2. **Find tour packages** — search or filter the available packages. Select a row to view its details, edit it, or delete it.
3. **Register a tourist / create a booking** — enter the tourist's details, select a package, choose a visit date, and set the booking status.
4. **Find tourists / bookings** — search tourist records, filter by booking status, view details, edit a record, cancel a booking, or delete a record.
5. **Refresh** — reload displayed records from the JSON data file.
6. **Export data** — use **File → Export Data as JSON** to save a copy of the current packages and tourist/booking records.


## 👥 Authors <a name="authors"></a>

👤 **Abigiya Tadesse**

* GitHub: [AbigiyaTY](https://github.com/AbigiyaTY)
* LinkedIn: [AbigiyaTY](https://www.linkedin.com/in/AbigiyaTY)


<p align="right">(<a href="#readme-top">Back to top</a>)</p>


---

## ❓ FAQ <a name="faq"></a>

**Does the application need MySQL, SQLite, or another database server?**

No. The application stores its records in a local JSON file and uses Qt Core file and JSON classes. A separate database installation is not required.

**How can I move or back up the data?**

Choose **File → Export Data as JSON** and save a copy to a location you can back up or transfer. The current interface provides export; it does not provide an import command.


<p align="right">(<a href="#readme-top">Back to top</a>)</p>


## 🤝 Contributing <a name="contributing"></a>

Contributions, issues, and feature requests are welcome!

Feel free to fork this repository and submit a pull request.

<p align="right">(<a href="#readme-top">Back to top</a>)</p>
