# Create a Web App: Store in Git/GitHub, Build with Jenkins, Scan with SonarQube & Trivy, Push to Docker Hub, and Deploy with Docker - Complete Beginner's Guide

## Table of Contents

 1. Introduction and Core Concepts
    * 1.1 What You Will Build
    * 1.2 Important Terms Defined
    * 1.3 Tools You Need to Install
    * 1.4 How All Pieces Fit Together
 2. Creating Your Simple Web Application
    * 2.1 Setting Up Your Project Folder
    * 2.2 Creating the HTML File (Structure)
    * 2.3 Creating the CSS File (Styling)
    * 2.4 Creating the JavaScript File (Interactivity)
    * 2.5 Testing Your Web Page Locally
 3. Introduction to Git and GitHub
    * 3.1 What is Version Control
    * 3.2 Git vs GitHub: Understanding the Difference
    * 3.3 Installing Git on Your Computer
    * 3.4 Configuring Git for First Time Use
    * 3.5 Creating a GitHub Account
 4. Storing Your Code with Git
    * 4.1 Initializing a Git Repository
    * 4.2 Understanding Git's Staging Area
    * 4.3 Making Your First Commit
    * 4.4 Checking Your Repository Status
 5. Pushing Code to GitHub
    * 5.1 Creating a Repository on GitHub
    * 5.2 Connecting Local Repository to GitHub
    * 5.3 Pushing Your Code to GitHub
    * 5.4 Verifying Your Code is Online
 6. Introduction to Jenkins
    * 6.1 What is Continuous Integration and Continuous Deployment (CI/CD)
    * 6.2 What is Jenkins and Why Use It
    * 6.3 Installing Jenkins on Your Computer
    * 6.4 Accessing the Jenkins Dashboard
    * 6.5 Installing Required Plugins in Jenkins
 7. Configuring Jenkins for Your Project
    * 7.1 Creating a New Jenkins Job
    * 7.2 Configuring Git Source Code Management
    * 7.3 Setting Up Build Triggers
    * 7.4 Adding Build Steps for Docker
 8. Introduction to SonarQube
    * 8.1 What is Code Quality and Code Security
    * 8.2 What is SonarQube and Why Use It
    * 8.3 Installing SonarQube with Docker
    * 8.4 Accessing SonarQube Dashboard
    * 8.5 Creating a SonarQube Project
 9. Introduction to Trivy
    * 9.1 What is Vulnerability Scanning
    * 9.2 What is Trivy and Why Use It
    * 9.3 Installing Trivy on Your Computer
    * 9.4 Understanding Trivy Scan Reports
10. Configuring SonarQube in Jenkins
    * 10.1 Installing SonarQube Scanner Plugin in Jenkins
    * 10.2 Adding SonarQube Server Configuration
    * 10.3 Creating SonarQube Authentication Token
    * 10.4 Adding SonarQube Credentials to Jenkins
11. Running SonarQube Scans from Jenkins
    * 11.1 Creating sonar-project.properties File
    * 11.2 Adding SonarQube Scan Stage to Jenkins
    * 11.3 Understanding SonarQube Quality Gates
    * 11.4 Viewing Scan Results in SonarQube
12. Introduction to Docker Hub
    * 12.1 What is Docker Hub
    * 12.2 Creating a Docker Hub Account
    * 12.3 Understanding Docker Hub Repositories
    * 12.4 Docker Hub vs GitHub: Key Differences
13. Creating a Dockerfile for Your Web App
    * 13.1 What is a Dockerfile
    * 13.2 Choosing a Base Image
    * 13.3 Writing Your First Dockerfile
    * 13.4 Understanding Each Instruction
14. Running Trivy Scans on Docker Images
    * 14.1 Understanding Image Vulnerabilities
    * 14.2 Running Trivy on Your Built Image
    * 14.3 Interpreting Trivy Scan Results
    * 14.4 Setting Trivy Severity Thresholds
15. Building and Tagging Docker Images for Docker Hub
    * 15.1 Understanding Docker Image Naming Convention
    * 15.2 Building an Image with Docker Hub Username
    * 15.3 Tagging an Existing Image for Docker Hub
    * 15.4 Verifying Your Image Tags
16. Pushing Docker Images to Docker Hub
    * 16.1 Logging into Docker Hub from Command Line
    * 16.2 Pushing Your Image to Docker Hub
    * 16.3 Verifying the Image is on Docker Hub
    * 16.4 Understanding Public vs Private Repositories
17. Configuring Jenkins to Push to Docker Hub
    * 17.1 Adding Docker Hub Credentials to Jenkins
    * 17.2 Modifying Jenkins Build Steps for Docker Hub
    * 17.3 Adding Docker Login to Jenkins Job
    * 17.4 Adding Docker Tag and Push Commands
18. Complete Jenkins Pipeline with Quality Gates
    * 18.1 Creating a Complete Jenkins Pipeline Script
    * 18.2 Understanding the Pipeline Stages
    * 18.3 Adding SonarQube Quality Gate Check
    * 18.4 Adding Trivy Vulnerability Gate Check
    * 18.5 Running the Pipeline Build
19. Deploying from Docker Hub
    * 19.1 Removing Local Images to Test Pull
    * 19.2 Pulling Your Image from Docker Hub
    * 19.3 Running a Container from Docker Hub Image
    * 19.4 Sharing Your Docker Hub Image with Others
20. Managing Docker Hub Images
    * 20.1 Listing Images on Docker Hub
    * 20.2 Adding Image Tags (Versioning)
    * 20.3 Deleting Images from Docker Hub
    * 20.4 Understanding Docker Hub Free Tier Limits
21. Complete Workflow Summary
    * 21.1 Step-by-Step Command Reference
    * 21.2 Troubleshooting Common Issues
    * 21.3 What To Do Next

---

## 1. Introduction and Core Concepts

### 1.1 What You Will Build

You will create a simple interactive web page with:

* A heading that displays "Welcome to My Docker App"
* A button that changes the background color when clicked
* A counter that tracks how many times the button was clicked
* Professional styling with rounded corners and shadow effects

Then you will:

* Store this code in Git and push it to GitHub
* Set up Jenkins to automatically detect code changes
* **Run SonarQube scans to check code quality and security**
* **Run Trivy scans to find vulnerabilities in Docker images**
* Configure Jenkins to build a Docker image from your code
* Push the Docker image to Docker Hub (cloud registry)
* Deploy your application by pulling and running the image from Docker Hub
* **Only proceed to deployment if both SonarQube and Trivy scans pass**

This complete pipeline ensures your code is high quality, secure, and free of known vulnerabilities before it ever reaches production.

### 1.2 Important Terms Defined

**HTML (HyperText Markup Language)**
The skeleton or framework of a webpage. It defines what content appears on the page, such as headings, buttons, and text.

**CSS (Cascading Style Sheets)**
The clothing and makeup of a webpage. It controls colors, fonts, spacing, and layout.

**JavaScript (JS)**
The brain of a webpage. It makes the page interactive, responding to button clicks, changing content without reloading, and performing calculations.

**Git**
A program on your computer that tracks changes to your code over time. Think of it as an unlimited "undo" button that also keeps a complete history.

**GitHub**
A website that stores Git repositories online. It acts like cloud storage for your code, allowing you to access it from anywhere and share with others.

**Repository (Repo)**
A folder that Git is watching. Every change to files inside this folder is recorded.

**Commit**
A snapshot of your code at a specific moment. Each commit has a unique ID and a description of what changed.

**Jenkins**
An automation server that builds, tests, and deploys your code automatically. Jenkins watches your GitHub repository and runs commands whenever code changes.

**CI/CD (Continuous Integration / Continuous Deployment)**
Continuous Integration means automatically merging and testing code changes frequently. Continuous Deployment means automatically releasing those changes to production.

**SonarQube**
An open-source platform that continuously inspects code quality and security. It detects bugs, vulnerabilities, code smells, and security hotspots.

**Quality Gate**
A set of conditions that code must meet before being allowed to proceed to deployment. For example, "no critical vulnerabilities" or "test coverage above 80%".

**Trivy**
A comprehensive vulnerability scanner for containers and other artifacts. It finds security issues in your Docker images, including vulnerabilities in the base image and your dependencies.

**Vulnerability**
A weakness in software that could be exploited by an attacker to perform unauthorized actions. Trivy checks databases of known vulnerabilities (CVEs).

**CVSS (Common Vulnerability Scoring System)**
A standard for rating the severity of vulnerabilities: Critical (9.0-10.0), High (7.0-8.9), Medium (4.0-6.9), Low (0.1-3.9).

**Docker Hub**
A cloud-based registry where you store and share Docker images. It is like GitHub but for Docker containers instead of source code.

**Image Tag**
A label attached to a Docker image that identifies its version. For example, `my-web-app:v1.0` or `my-web-app:latest`.

**Push (Docker)**
The action of uploading a Docker image from your computer to a registry like Docker Hub.

**Pull (Docker)**
The action of downloading a Docker image from a registry like Docker Hub to your computer.

**Dockerfile**
A text file containing instructions that Docker reads to build an image. Each instruction adds a layer to the image.

**Container**
A lightweight, standalone package that contains your application and its dependencies. It runs identically on any computer.

**Port**
A communication endpoint on your computer. Web applications typically use port 80, but you will use port 8080 to avoid conflicts.

### 1.3 Tools You Need to Install

Before starting, download and install these tools in the order shown:

**Step 1: Install a Code Editor**

* Open your web browser
* Go to https://code.visualstudio.com
* Click the download button for your operating system (Windows, Mac, or Linux)
* Open the downloaded file
* Follow the installation wizard using default settings
* Launch Visual Studio Code after installation

**Step 2: Install Git**

* Open your web browser
* Go to https://git-scm.com/downloads
* Click the download button for your operating system
* Open the downloaded file
* Click through the installation wizard using all default settings
* After installation, open Command Prompt (Windows) or Terminal (Mac/Linux)
* Type `git --version` and press Enter
* You should see version information appear

**Step 3: Install Docker Desktop**

* Open your web browser
* Go to https://docker.com/products/docker-desktop
* Click the download button for your operating system
* Open the downloaded file
* Follow installation wizard with default settings
* After installation, restart your computer
* Launch Docker Desktop from your applications menu
* Wait for the whale icon to show it is running

**Step 4: Install Jenkins**

Jenkins requires Java to run. Install Java first.

**Installing Java:**

* Open your web browser
* Go to https://adoptium.net
* Click the download button for your operating system
* Open the downloaded file
* Follow the installation wizard with default settings

**Installing Jenkins on Windows:**

* Open your web browser
* Go to https://jenkins.io/download
* Click on **Windows** under the "LTS" section
* Download the .msi file
* Open the downloaded file
* Click **Next** through the installation wizard
* Choose the default installation directory
* When asked for credentials, select **Run service as LocalSystem**
* Click **Install**
* After installation, your browser opens to http://localhost:8080

**Installing Jenkins on Mac:**

* Open your web browser
* Go to https://jenkins.io/download
* Click on **Mac OS X** under the "LTS" section
* Download the .dmg file
* Open the downloaded file
* Drag Jenkins to the Applications folder
* Open Terminal
* Type `brew install jenkins-lts` (if you have Homebrew installed)

**Installing Jenkins on Linux (Ubuntu/Debian):**

* Open Terminal
* Type the following commands one at a time:

```bash
wget -q -O - https://pkg.jenkins.io/debian-stable/jenkins.io.key | sudo apt-key add -
```

```bash
sudo sh -c 'echo deb https://pkg.jenkins.io/debian-stable binary/ > /etc/apt/sources.list.d/jenkins.list'
```

```bash
sudo apt update
```

```bash
sudo apt install jenkins
```

```bash
sudo systemctl start jenkins
```

```bash
sudo systemctl enable jenkins
```

**Step 5: Install Trivy**

**On macOS:**

```bash
brew install aquasecurity/trivy/trivy
```

**On Linux:**

```bash
sudo apt-get install wget apt-transport-https gnupg lsb-release
wget -qO - https://aquasecurity.github.io/trivy-repo/deb/public.key | sudo apt-key add -
echo deb https://aquasecurity.github.io/trivy-repo/deb $(lsb_release -sc) main | sudo tee -a /etc/apt/sources.list.d/trivy.list
sudo apt-get update
sudo apt-get install trivy
```

**On Windows:**

```bash
choco install trivy
```

Or download from https://github.com/aquasecurity/trivy/releases

**Verify Trivy installation:**

```bash
trivy --version
```

### 1.4 How All Pieces Fit Together

The complete workflow follows this sequence:

 1. Write HTML, CSS, and JavaScript code in Visual Studio Code
 2. Save all files inside one project folder
 3. Initialize Git in that folder to start tracking changes
 4. Commit your code to create a permanent snapshot
 5. Create a repository on GitHub
 6. Push your committed code from your computer to GitHub
 7. Jenkins detects the new code (either manually or automatically)
 8. Jenkins downloads the code from GitHub
 9. **Jenkins runs SonarQube scan on the source code**
10. **If SonarQube quality gate fails, Jenkins stops the pipeline**
11. Jenkins reads the Dockerfile and builds a Docker image
12. **Jenkins runs Trivy vulnerability scan on the built image**
13. **If Trivy finds high/critical vulnerabilities, Jenkins stops the pipeline**
14. Jenkins tags the image with Docker Hub naming
15. Jenkins logs into Docker Hub
16. Jenkins pushes the image to Docker Hub
17. Jenkins stops any existing container running the old version
18. Jenkins pulls the latest image from Docker Hub
19. Jenkins runs a new container from the Docker Hub image
20. You access your web page through your web browser

Every time you push changes to GitHub, Jenkins automatically scans, builds, scans again, pushes, and deploys. Only code that passes both quality and security gates reaches production.

---

## 2. Creating Your Simple Web Application

### 2.1 Setting Up Your Project Folder

**Step 1: Create a new folder for your project**

* Open Visual Studio Code
* Click **File** in the top menu
* Click **Open Folder** (not Open File)
* Navigate to your Desktop or Documents folder
* Click **New Folder** button
* Name the folder `my-docker-webapp`
* Click **Select Folder** or **Open**

**Step 2: Create the necessary files**

* In Visual Studio Code, look at the left sidebar (Explorer panel)
* Hover over your folder name `MY-DOCKER-WEBAPP`
* Click the **New File** icon (document with a plus sign)
* Type exactly: `index.html` and press Enter
* Click the **New File** icon again
* Type exactly: `style.css` and press Enter
* Click the **New File** icon again
* Type exactly: `script.js` and press Enter

You should now see three files listed in the Explorer sidebar.

### 2.2 Creating the HTML File (Structure)

HTML provides the structural foundation of your webpage. Every HTML document starts with a doctype declaration, followed by html, head, and body tags.

Open `index.html` by clicking on it in the Explorer sidebar.

Copy and paste the complete code below into `index.html`:

```html
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>My Docker Web App</title>
    <link rel="stylesheet" href="style.css">
</head>
<body>
    <div class="container">
        <h1>Welcome to My Docker App</h1>
        <p>This web page is scanned by SonarQube and Trivy before deployment</p>
        <div class="counter-box">
            <p>Button clicked: <span id="clickCount">0</span> times</p>
            <button id="clickButton">Click Me!</button>
            <button id="resetButton">Reset Counter</button>
        </div>
        <button id="colorButton">Change Background Color</button>
    </div>
    <script src="script.js"></script>
</body>
</html>
```

The code above creates a webpage with a main title, a description, a counter display, and three buttons. The `<link>` tag connects the CSS file for styling. The `<script>` tag at the bottom connects the JavaScript file for interactivity.

### 2.3 Creating the CSS File (Styling)

CSS makes your webpage visually appealing. You will add colors, spacing, rounded corners, and shadow effects.

Open `style.css` by clicking on it in the Explorer sidebar.

Copy and paste the complete code below into `style.css`:

```css
* {
    margin: 0;
    padding: 0;
    box-sizing: border-box;
}

body {
    font-family: Arial, Helvetica, sans-serif;
    background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
    min-height: 100vh;
    display: flex;
    justify-content: center;
    align-items: center;
}

.container {
    background-color: white;
    border-radius: 20px;
    padding: 40px;
    box-shadow: 0 20px 60px rgba(0,0,0,0.3);
    text-align: center;
    max-width: 500px;
    width: 90%;
}

h1 {
    color: #333;
    margin-bottom: 15px;
    font-size: 28px;
}

p {
    color: #666;
    margin-bottom: 30px;
    line-height: 1.6;
}

.counter-box {
    background-color: #f0f0f0;
    padding: 20px;
    border-radius: 15px;
    margin-bottom: 20px;
}

button {
    background-color: #667eea;
    color: white;
    border: none;
    padding: 12px 24px;
    margin: 8px;
    border-radius: 8px;
    cursor: pointer;
    font-size: 16px;
    transition: transform 0.2s;
}

button:hover {
    transform: scale(1.05);
    background-color: #5a67d8;
}

#clickCount {
    font-size: 32px;
    font-weight: bold;
    color: #667eea;
}
```

The CSS sets a purple gradient background, centers the white card in the middle of the screen, adds rounded corners and shadows to the card, styles all buttons with hover effects, and makes the counter number large and purple.

### 2.4 Creating the JavaScript File (Interactivity)

JavaScript adds the interactive behavior to your webpage. You will track button clicks, update the counter display, and change background colors.

Open `script.js` by clicking on it in the Explorer sidebar.

Copy and paste the complete code below into `script.js`:

```javascript
let clickCount = 0;

const clickCountElement = document.getElementById('clickCount');
const clickButton = document.getElementById('clickButton');
const resetButton = document.getElementById('resetButton');
const colorButton = document.getElementById('colorButton');
const bodyElement = document.body;

function updateCounterDisplay() {
    clickCountElement.textContent = clickCount;
}

clickButton.addEventListener('click', function() {
    clickCount = clickCount + 1;
    updateCounterDisplay();
});

resetButton.addEventListener('click', function() {
    clickCount = 0;
    updateCounterDisplay();
});

colorButton.addEventListener('click', function() {
    const colors = ['#667eea', '#764ba2', '#ff6b6b', '#4ecdc4', '#45b7d1'];
    const randomColor = colors[Math.floor(Math.random() * colors.length)];
    bodyElement.style.background = `linear-gradient(135deg, ${randomColor} 0%, ${randomColor}dd 100%)`;
});
```

The code initializes a counter variable at zero. It finds each button and the counter display element on the page. The click button adds 1 to the counter and updates the display. The reset button sets the counter back to zero. The color button picks a random color from an array and changes the background gradient.

### 2.5 Testing Your Web Page Locally

Before adding Git, Docker, Jenkins, or security scanning, verify your web page works correctly.

**Method 1: Open directly in browser**

* In Visual Studio Code, right-click on `index.html` in the Explorer sidebar
* Click **Reveal in File Explorer** (Windows) or **Reveal in Finder** (Mac)
* Double-click the `index.html` file
* Your default browser opens showing the webpage
* Test each button to confirm they work

**Method 2: Use Live Server (recommended for development)**

* In Visual Studio Code, click the **Extensions** icon (four squares) in left sidebar
* Type "Live Server" in the search box
* Click **Install** on the extension by Ritwick Dey
* After installation, right-click anywhere inside `index.html`
* Click **Open with Live Server**
* Your browser opens at http://127.0.0.1:5500
* The page automatically refreshes when you save changes

If the page loads and all buttons work correctly, your web application is ready for version control.

---

## 3. Introduction to Git and GitHub

### 3.1 What is Version Control

Version control is a system that records changes to files over time. You can recall specific versions later, compare changes between versions, and revert files back to a previous state.

Think of version control like saving a game. You can save at any point, try new things, and if something breaks, you load a previous save. Git saves your entire project history, not just one save point.

Without version control, you might have folders named `final_version`, `final_version2`, `final_version_REAL`, and `final_version_REAL2`. Git eliminates this chaos.

### 3.2 Git vs GitHub: Understanding the Difference

**Git** is the engine. It runs on your computer and handles all the version control logic. Git works completely offline.

**GitHub** is the garage. It is a website that stores your Git repositories online. GitHub requires an internet connection and provides features like backup, collaboration, and code sharing.

Local repository (your computer) → Git tracks changes → GitHub (online backup)

You can use Git without GitHub, but you cannot use GitHub without Git.

### 3.3 Installing Git on Your Computer

If you completed section 1.3, Git is already installed. Verify the installation:

* Open Command Prompt (Windows) or Terminal (Mac/Linux)
* Type `git --version` and press Enter
* The response should show something like `git version 2.40.0`

If Git is not recognized, reinstall using the steps in section 1.3.

### 3.4 Configuring Git for First Time Use

Git needs to know your identity because every commit is stamped with a name and email. This does not need to match your GitHub email, but using the same email is helpful.

Open Command Prompt or Terminal and type these commands one at a time, pressing Enter after each:

```bash
git config --global user.name "Your Full Name"
```

Replace "Your Full Name" with your actual name.

```bash
git config --global user.email "your.email@example.com"
```

Replace "your.email@example.com" with your actual email address.

To verify your configuration worked:

```bash
git config --global --list
```

You should see your name and email displayed.

### 3.5 Creating a GitHub Account

If you already have a GitHub account, skip to section 4.

**Step 1: Sign up for GitHub**

* Open your web browser
* Go to https://github.com
* Click **Sign up** in the top right corner
* Enter your email address
* Create a strong password
* Choose a username (this will be public)
* Complete the verification puzzle
* Click **Create account**

**Step 2: Verify your email**

* Check your email inbox for a message from GitHub
* Click the verification link in the email
* Your account is now active

---

## 4. Storing Your Code with Git

### 4.1 Initializing a Git Repository

A Git repository is simply a folder that Git is watching. Initializing creates a hidden `.git` folder inside your project directory where Git stores all history.

**Step 1: Open Terminal in your project folder**

* In Visual Studio Code, click **Terminal** in the top menu
* Click **New Terminal**
* A panel opens at the bottom of Visual Studio Code

**Step 2: Verify you are in the correct folder**
In the terminal, type:

```bash
pwd
```

On Windows, type:

```cmd
cd
```

The output should show the path ending with `my-docker-webapp`

**Step 3: Initialize the repository**
In the terminal, type:

```bash
git init
```

The output should say: `Initialized empty Git repository in [your path]/.git/`

### 4.2 Understanding Git's Staging Area

Git has three main areas:

**Working Directory** - Your project folder where you edit files (index.html, style.css, script.js)

**Staging Area** - A temporary holding area where you prepare files before committing

**Repository** - Where Git permanently stores committed snapshots

Think of staging like packing a suitcase. You select which items (files) to put in the suitcase (staging area), then you seal it and label it (commit).

### 4.3 Making Your First Commit

**Step 1: Check which files Git sees**

In the terminal, type:

```bash
git status
```

The output shows untracked files in red: index.html, style.css, script.js

**Step 2: Stage all files**
In the terminal, type:

```bash
git add .
```

The dot (.) means "all files in the current folder"

**Step 3: Verify files are staged**
Type `git status` again. The files should now appear in green under "Changes to be committed"

**Step 4: Commit the staged files**
In the terminal, type:

```bash
git commit -m "Initial commit: Add HTML, CSS, and JavaScript files"
```

The `-m` flag means "message" and the text in quotes describes what changed.

The output shows how many files changed and how many insertions (lines added).

### 4.4 Checking Your Repository Status

View your commit history:

```bash
git log
```

You should see one commit with your message, your name, email, and a long hexadecimal string (the commit ID). Press `q` to exit the log view.

View what has changed since your last commit (should show nothing because no files changed):

```bash
git status
```

Your working directory is clean, meaning all changes are committed.

---

## 5. Pushing Code to GitHub

### 5.1 Creating a Repository on GitHub

**Step 1: Log into GitHub**

* Open your browser
* Go to https://github.com
* Click **Sign in** (top right)
* Enter your username/email and password

**Step 2: Create new repository**

* Click the **+** icon in the top right corner
* Click **New repository**
* In the "Repository name" field, type: `my-docker-webapp`
* In the "Description" field, type: `A web app with Jenkins CI/CD, SonarQube, Trivy, and Docker Hub`
* Leave "Public" selected (or choose Private if desired)
* Do NOT check "Add a README file"
* Do NOT check "Add .gitignore"
* Do NOT choose a license
* Click the green **Create repository** button

### 5.2 Connecting Local Repository to GitHub

After creating the repository, GitHub shows instructions. You need the commands that start with `git remote add origin`.

**Step 1: Add the remote connection**
Copy the exact command below, but replace YOUR-USERNAME with your actual GitHub username:

```bash
git remote add origin https://github.com/YOUR-USERNAME/my-docker-webapp.git
```

For example, if your username is `johndoe`, the command is:

```bash
git remote add origin https://github.com/johndoe/my-docker-webapp.git
```

Type this command in your Visual Studio Code terminal and press Enter.

**Step 2: Verify the remote connection**

```bash
git remote -v
```

You should see two lines showing `origin` with fetch and push URLs.

### 5.3 Pushing Your Code to GitHub

**Step 1: Push the main branch**

```bash
git push -u origin main
```

If that command fails, try:

```bash
git push -u origin master
```

GitHub recently changed from `master` to `main` as the default branch name. Your local repository may still use `master`.

**Step 2: Enter your GitHub credentials**

* A window may pop up asking for your GitHub username and password
* Enter your GitHub username
* For the password, you must use a "Personal Access Token" not your account password

**Creating a Personal Access Token:**

* Go to GitHub.com
* Click your profile picture (top right)
* Click **Settings**
* Click **Developer settings** (bottom left)
* Click **Personal access tokens**
* Click **Tokens (classic)**
* Click **Generate new token** then **Generate new token (classic)**
* Name it "Jenkins SonarQube Trivy Guide"
* Check the box next to **repo** (full control of private repositories)
* Scroll down and click **Generate token**
* Copy the token immediately (you cannot see it again)
* Paste this token when Git asks for a password

### 5.4 Verifying Your Code is Online

**Step 1: Refresh your GitHub repository page**
Go back to the browser tab showing your GitHub repository. Refresh the page.

You should now see all three files (index.html, style.css, script.js) listed.

**Step 2: View the files**

* Click on `index.html` to see its contents
* Click on `style.css` to see its contents
* Click on `script.js` to see its contents

Your code is now backed up online and accessible from any computer, including your Jenkins server.

---

## 6. Introduction to Jenkins

### 6.1 What is Continuous Integration and Continuous Deployment (CI/CD)

**Continuous Integration (CI)** means that developers regularly merge their code changes into a central repository. Each merge triggers an automated build and test process. This catches problems early, when they are easier to fix.
**Continuous Deployment (CD)** means that every change that passes the automated tests is automatically deployed to production. No human intervention is required. Users see new features and fixes immediately.

Think of CI/CD like an automated factory assembly line. Code goes in one end, tested and deployed applications come out the other end, with robots (automation) doing all the work between.

### 6.2 What is Jenkins and Why Use It

Jenkins is an open-source automation server. It helps developers build, test, and deploy their software automatically.

Jenkins can:

* Watch your GitHub repository for changes
* Download the latest code when changes are detected
* Run any command you specify (build commands, test commands, deploy commands)
* **Integrate with SonarQube to scan code quality**
* **Run Trivy to scan Docker images for vulnerabilities**
* Build Docker images and push them to Docker Hub
* Send notifications about success or failure
* Run builds on a schedule (every night, every hour)

You need Jenkins because manually running SonarQube scans, Trivy scans, Docker builds, and deployments every time you change code becomes tedious. Jenkins automates this process so you can focus on writing code.

### 6.3 Installing Jenkins on Your Computer

If you completed section 1.3, Jenkins is already installed. Verify the installation:

**Step 1: Check if Jenkins is running**

* Open your web browser
* Go to http://localhost:8080

If Jenkins is running, you see an "Unlock Jenkins" page. If not, start Jenkins:

**Starting Jenkins on Windows:**

* Open the Start menu
* Type "Services"
* Open the Services application
* Find "Jenkins" in the list
* Right-click and select **Start**

**Starting Jenkins on Mac:**

* Open Terminal
* Type `brew services start jenkins-lts`

**Starting Jenkins on Linux:**

* Open Terminal
* Type `sudo systemctl start jenkins`

**Step 2: Unlock Jenkins (first time only)**

* On the "Unlock Jenkins" page, you need the initial admin password
* Open Command Prompt or Terminal
* Type the following command:

On Windows:

```cmd
type C:\ProgramData\Jenkins\.jenkins\secrets\initialAdminPassword
```

On Mac:

```bash
cat /Users/Shared/Jenkins/Home/secrets/initialAdminPassword
```

On Linux:

```bash
sudo cat /var/lib/jenkins/secrets/initialAdminPassword
```

* Copy the long string of characters
* Paste it into the "Administrator password" field in your browser
* Click **Continue**

**Step 3: Install suggested plugins**

* On the next screen, click **Install suggested plugins**
* Jenkins downloads and installs the most common plugins
* This takes 2-5 minutes depending on your internet speed

**Step 4: Create admin user**

* Fill out the form with:
  * Username: `admin`
  * Password: `admin123` (or choose your own)
  * Full name: `Jenkins Admin`
  * Email: `admin@example.com`
* Click **Save and Continue**

**Step 5: Set Jenkins URL**

* Leave the URL as `http://localhost:8080`
* Click **Save and Finish**
* Click **Start using Jenkins**

### 6.4 Accessing the Jenkins Dashboard

The Jenkins dashboard is your control center. From here you:

* Create new jobs (projects)
* View build history
* Check build status (green check for success, red circle for failure)
* Configure Jenkins settings

After logging in, you see:

* Left sidebar with navigation menu
* Center area showing "Welcome to Jenkins!"
* "Build Executor Status" showing available build slots

Bookmark http://localhost:8080 in your browser. You will visit this page frequently.

### 6.5 Installing Required Plugins in Jenkins

Plugins extend Jenkins with additional features. You need plugins for Git, Docker, SonarQube, and Pipeline support.

**Step 1: Access plugin manager**

* On the Jenkins dashboard, click **Manage Jenkins** (left sidebar)
* Click **Plugins**
* Click **Available plugins** tab

**Step 2: Install Git plugin**

* In the search box, type `Git`
* Check the box next to **Git Plugin**
* Also check **Git Client Plugin** (it may be selected automatically)

**Step 3: Install Docker plugins**

* Clear the search box
* Type `Docker`
* Check the following plugins:
  * **Docker Plugin**
  * **Docker Commons Plugin**
  * **Docker Pipeline**
  * **CloudBees Docker Build and Publish**

**Step 4: Install SonarQube plugins**

* Clear the search box
* Type `SonarQube`
* Check **SonarQube Scanner** plugin

**Step 5: Install Pipeline plugin**

* Clear the search box
* Type `Pipeline`
* Check **Pipeline Plugin**

**Step 6: Install Docker Hub credentials plugin**

* Clear the search box
* Type `Plain Credentials`
* Check **Plain Credentials Plugin** (if not already installed)

**Step 7: Install the plugins**

* Click **Install without restart** button at the bottom
* Wait for all plugins to download and install
* When finished, click **Back to Dashboard**

---

## 7. Configuring Jenkins for Your Project

### 7.1 Creating a New Jenkins Job

A Jenkins job (also called a project) contains all configuration for building, scanning, pushing to Docker Hub, and deploying your specific application.

**Step 1: Create a new job**

* On the Jenkins dashboard, click **New Item** (left sidebar)
* In the "Enter an item name" field, type: `my-docker-webapp-scan-build-deploy`
* Click **Pipeline** (not Freestyle)
* Click **OK** button at the bottom

**Step 2: General configuration**

* In the "General" section, add a description:
  * Type: `Pipeline that runs SonarQube and Trivy scans, then builds and deploys to Docker`
* Check **Discard old builds**
  * In "Days to keep builds" type: `7`
  * In "Max # of builds to keep" type: `10`

### 7.2 Configuring Git Source Code Management

This tells Jenkins where to find your code and how to download it.

**Step 1: Find your GitHub repository URL**

* Open your browser and go to GitHub
* Navigate to your `my-docker-webapp` repository
* Click the green **Code** button
* Copy the HTTPS URL

**Step 2: Configure the Pipeline**

* Scroll to **Pipeline** section
* For "Definition", select **Pipeline script from SCM**
* For "SCM", select **Git**
* In "Repository URL", paste your GitHub URL
* In "Branches to build", type: `*/main`
* In "Script Path", type: `Jenkinsfile`
* Click **Save**

You will create the Jenkinsfile in a later section.

### 7.3 Setting Up Build Triggers

Build triggers determine when Jenkins runs your job.

**For manual builds (testing):**

* Leave no triggers checked
* You will click **Build Now** manually each time

**For automatic builds (recommended):**

* In your job configuration, scroll to **Build Triggers**
* Check **Poll SCM**
* In the "Schedule" field, type: `* * * * *`
* This tells Jenkins to check GitHub every minute for changes

The five asterisks represent minute, hour, day of month, month, day of week. `* * * * *` means every minute.

### 7.4 Adding Build Steps for Docker (Handled in Pipeline)

With Pipeline jobs, you do not add individual build steps. Instead, you define all stages in a Jenkinsfile. You will create this file in section 18.

---

## 8. Introduction to SonarQube

### 8.1 What is Code Quality and Code Security

**Code Quality** refers to how maintainable, reliable, and efficient your code is. Poor quality code includes:

* Duplicated code (same code copied in multiple places)
* Complex functions that are hard to understand
* Code that does nothing (dead code)
* Inconsistent naming and formatting

**Code Security** refers to vulnerabilities in your code that attackers could exploit:

* SQL injection (user input directly used in database queries)
* Cross-site scripting (XSS) (user input displayed without sanitization)
* Hardcoded passwords or API keys
* Insecure authentication logic

SonarQube automatically detects all these issues.

### 8.2 What is SonarQube and Why Use It

SonarQube is an open-source platform that continuously inspects code quality and security. It works by analyzing your source code and generating a detailed report.

**SonarQube detects:**

* **Bugs** - Code that will definitely cause problems (e.g., null pointer access)
* **Vulnerabilities** - Security weaknesses that attackers could exploit
* **Code Smells** - Maintainability issues that make code hard to change
* **Security Hotspots** - Areas that need manual security review
* **Duplications** - Copy-pasted code that should be refactored
* **Test Coverage** - How much of your code is tested

**Why use SonarQube in CI/CD:**

* Catch problems before they reach production
* Enforce quality standards automatically
* Track code quality over time with trend graphs
* Block deployment if quality falls below thresholds (Quality Gates)

Without SonarQube, code quality is subjective and varies between developers. With SonarQube, you have objective, automated quality measurement.

### 8.3 Installing SonarQube with Docker

The easiest way to run SonarQube is using Docker. SonarQube requires significant memory (at least 2GB).

**Step 1: Pull the SonarQube Docker image**

Open a terminal and type:

```bash
docker pull sonarqube:lts-community
```

The `lts-community` tag is the long-term support version of SonarQube Community Edition (free).

**Step 2: Run SonarQube container**

```bash
docker run -d --name sonarqube -p 9000:9000 -e SONAR_ES_BOOTSTRAP_CHECKS_DISABLE=true sonarqube:lts-community
```

The `-d` flag runs in detached mode (background). `--name sonarqube` gives the container a name. `-p 9000:9000` maps port 9000 on your computer to port 9000 in the container. The environment variable disables Elasticsearch bootstrap checks (required for single-node development).

**Step 3: Wait for SonarQube to start**

SonarQube takes 30-60 seconds to start. Check the logs:

```bash
docker logs sonarqube --tail 50
```

Wait until you see: "SonarQube is operational"

**Step 4: Verify SonarQube is running**

* Open your browser
* Go to http://localhost:9000
* You should see the SonarQube login page

### 8.4 Accessing SonarQube Dashboard

**Step 1: Log into SonarQube**

* Default username: `admin`
* Default password: `admin`

**Step 2: Change the default password**

* SonarQube prompts you to change the password immediately
* Enter a new password (e.g., `admin123`)
* Click **Change**

**Step 3: Explore the dashboard**

The SonarQube dashboard shows:

* Projects (none yet)
* Quality Gates (default ones included)
* Security Reports
* Issues by severity

### 8.5 Creating a SonarQube Project

**Step 1: Create a new project**

* Click **Create new project** (or **Projects → Create project**)
* In "Project key" type: `my-docker-webapp`
* In "Display name" type: `My Docker Web App`
* Click **Set up**

**Step 2: Choose analysis method**

* Select **Locally** (since Jenkins will run the scanner)
* You see instructions with a token
* Copy the token (looks like `sqp_abc123def456`)
* **Save this token** - you need it for Jenkins configuration

**Step 3: Note the SonarQube server URL**

Your SonarQube server is at `http://localhost:9000`. Jenkins needs this URL to send scan results.

---

## 9. Introduction to Trivy

### 9.1 What is Vulnerability Scanning

Vulnerability scanning checks your software against databases of known security weaknesses. Each known weakness has a CVE (Common Vulnerabilities and Exposures) identifier, a description, and a severity rating.

**Common vulnerability sources:**

* Outdated base images (e.g., old nginx with known exploits)
* Outdated dependencies (e.g., old JavaScript libraries with CVEs)
* Operating system packages with known vulnerabilities
* Configuration issues that expose sensitive data

A vulnerability scanner like Trivy compares every component in your Docker image against multiple vulnerability databases (NVD, Red Hat, Alpine, etc.).

### 9.2 What is Trivy and Why Use It

Trivy (pronounced "trivy" like "trivia") is a comprehensive vulnerability scanner designed for containers. It is created by Aqua Security and is open-source.

**Why Trivy stands out:**

* **Fast** - Scans a large image in seconds
* **Comprehensive** - Detects vulnerabilities in OS packages, language dependencies, and application code
* **Easy to use** - Single command with no complex configuration
* **CI/CD native** - Returns exit codes (fail/success) for automation
* **No database setup** - Downloads vulnerability databases automatically

**What Trivy scans:**

* OS packages (Alpine, Debian, Ubuntu, CentOS, etc.)
* Language-specific packages (npm, pip, gem, etc.)
* Application dependencies
* Configuration files (Dockerfile, Kubernetes, Terraform)
* Secret detection (hardcoded passwords, API keys)

Without Trivy, you might deploy a Docker image with known critical vulnerabilities that could be exploited by attackers.

### 9.3 Installing Trivy on Your Computer

If you completed section 1.3, Trivy is already installed. Verify the installation:

**Step 1: Check Trivy version**

Open a terminal and type:

```bash
trivy --version
```

You should see version information.

**Step 2: Update Trivy vulnerability database**

```bash
trivy image --download-db-only
```

This downloads the latest vulnerability database. Trivy updates automatically when you run scans.

### 9.4 Understanding Trivy Scan Reports

A Trivy scan report shows:

**Severity levels:**

* **CRITICAL** (red) - Must fix immediately, exploitable remotely
* **HIGH** (orange) - Should fix soon, significant risk
* **MEDIUM** (yellow) - Consider fixing in next release
* **LOW** (blue) - Low risk, may fix later

**Example vulnerability entry:**

```text
nginx (alpine 3.18.0)
=====================
Total: 3 (UNKNOWN: 0, LOW: 1, MEDIUM: 1, HIGH: 1, CRITICAL: 0)

+---------+------------------+----------+-------------------+---------------+
| LIBRARY | VULNERABILITY ID | SEVERITY | INSTALLED VERSION | FIXED VERSION |
+---------+------------------+----------+-------------------+---------------+
| nginx   | CVE-2023-12345   | HIGH     | 1.22.0            | 1.24.0        |
+---------+------------------+----------+-------------------+---------------+
```

This tells you:

* The vulnerable component (nginx)
* The CVE identifier (CVE-2023-12345)
* The severity (HIGH)
* The version you have (1.22.0)
* The version that fixes it (1.24.0)

---

## 10. Configuring SonarQube in Jenkins

### 10.1 Installing SonarQube Scanner Plugin in Jenkins

If you installed the SonarQube Scanner plugin in section 6.5, it is already installed. Verify:

**Step 1: Check installed plugins**

* Go to Jenkins dashboard
* Click **Manage Jenkins**
* Click **Plugins**
* Click **Installed plugins** tab
* Search for "SonarQube Scanner"
* If not installed, go to Available plugins and install it

**Step 2: Configure SonarQube scanner globally**

* Go to **Manage Jenkins → Tools**
* Scroll to **SonarQube Scanner installations**
* Click **Add SonarQube Scanner**
* Name: `SonarQubeScanner`
* Check **Install automatically**
* Click **Save**

### 10.2 Adding SonarQube Server Configuration

**Step 1: Navigate to SonarQube server configuration**

* Go to **Manage Jenkins → Configure System**
* Scroll to **SonarQube servers** section
* Click **Add SonarQube Server**

**Step 2: Fill in SonarQube server details**

* Name: `SonarQubeLocal`
* Server URL: `http://localhost:9000`
* Server authentication token: (leave blank for now - add in next step)
* Click **Apply**

### 10.3 Creating SonarQube Authentication Token

Jenkins needs a token to authenticate with SonarQube.

**Step 1: Generate token in SonarQube**

* Open SonarQube at http://localhost:9000
* Log in (admin / your password)
* Click your profile picture (top right)
* Click **My Account**
* Click **Security** tab
* In "Generate Tokens" section, enter a name: `jenkins-token`
* Click **Generate**
* **Copy the token immediately** (looks like `squ_abc123def456`)

**Step 2: Add token to Jenkins**

* Go back to Jenkins **Configure System**
* Scroll to **SonarQube servers**
* Next to "Server authentication token", click **Add → Jenkins**
* In "Kind" select **Secret text**
* In "Secret" paste your SonarQube token
* In "ID" type: `sonarqube-token`
* In "Description" type: `Token for SonarQube server`
* Click **Add**
* Now select this token from the dropdown
* Click **Save**

### 10.4 Adding SonarQube Credentials to Jenkins

The token you just added is already stored. No additional credentials needed.

To verify the connection:

* Go to Jenkins dashboard
* Click **Manage Jenkins → Configure System**
* Scroll to SonarQube servers
* Click **Test Connection**
* You should see "Success" message

---

## 11. Running SonarQube Scans from Jenkins

### 11.1 Creating sonar-project.properties File

SonarQube needs a configuration file that tells it what to scan. Create this file in your project.

**Step 1: Create sonar-project.properties**

In Visual Studio Code, create a new file in your project folder called `sonar-project.properties`

Copy and paste the following content:

```properties
sonar.projectKey=my-docker-webapp

sonar.projectName=My Docker Web App

sonar.projectVersion=1.0

sonar.sources=.

sonar.exclusions=**/node_modules/**, **/*.test.js

sonar.language=js

sonar.javascript.file.suffixes=.js

sonar.sourceEncoding=UTF-8
```

The sonar.projectKey must match the project key you created in SonarQube (my-docker-webapp). The sonar.sources tells SonarQube to scan all files in the current directory. The sonar.exclusions tells SonarQube to skip certain folders.

**Step 2: Add CSS and HTML support (optional)**

For better scanning, add these lines to the file:

```properties
sonar.javascript.file.suffixes=.js,.html

sonar.css.file.suffixes=.css
```

**Step 3: Commit and push the properties file**

```bash
git add sonar-project.properties
git commit -m "Add SonarQube configuration file"
git push
```

### 11.2 Adding SonarQube Scan Stage to Jenkins

You will add the SonarQube scan stage to your Jenkinsfile in section 18. The key command Jenkins will run is:

```bash
sonar-scanner -Dsonar.projectKey=my-docker-webapp -Dsonar.sources=.
```

### 11.3 Understanding SonarQube Quality Gates

A Quality Gate is a set of conditions that must be met for the code to be considered "production-ready."

**Default SonarQube Quality Gate conditions:**

* No new bugs
* No new vulnerabilities
* No new security hotspots that are not reviewed
* Code coverage on new code must be at least 80%
* Duplicated lines on new code must be less than 3%

**How quality gates work in CI/CD:**

1. Jenkins runs SonarQube scan
2. SonarQube analyzes code and reports issues
3. SonarQube compares results against the Quality Gate
4. If Quality Gate passes → OK to continue
5. If Quality Gate fails → Jenkins stops the pipeline

**Viewing Quality Gate status:**

SonarQube returns one of these statuses:

* **OK** (green) - All conditions met
* **WARN** (yellow) - Some conditions not met but not failing
* **ERROR** (red) - Failing conditions, gate not passed

### 11.4 Viewing Scan Results in SonarQube

**Step 1: Run a scan from Jenkins**

After you set up the Jenkins pipeline (section 18), run a build.

**Step 2: View results in SonarQube**

* Open http://localhost:9000
* Click on **Projects**
* Click on **My Docker Web App**

**What you see:**

* **Overall Quality Gate** - Passed or Failed
* **Reliability** - Bugs found
* **Security** - Vulnerabilities found
* **Maintainability** - Code smells
* **Coverage** - Code coverage (0% since no tests yet)
* **Duplications** - Duplicated code percentage

**Step 3: Drill down into specific issues**

* Click on **Issues** tab
* Filter by severity (Blocker, Critical, Major, Minor, Info)
* Click on any issue to see:
  * Where in the code it occurs
  * Why it is a problem
  * How to fix it

---

## 12. Introduction to Docker Hub

### 12.1 What is Docker Hub

Docker Hub is the world's largest cloud-based registry service for finding, storing, and sharing container images. Think of it as an app store or cloud storage specifically built for Docker images.

When you build a Docker image on your computer, it only exists locally. By uploading (pushing) it to Docker Hub, you can download (pull) and run that exact same image on any other server, cloud provider, or teammate's computer.

### 12.2 Creating a Docker Hub Account

If you do not already have a Docker Hub account, follow these steps:

* Open your web browser and go to https://hub.docker.com
* Click **Sign Up**
* Choose a **Docker ID** (this is your public username—keep it simple and lowercase, e.g., `johndoe`)
* Enter your email address and create a strong password
* Complete the verification and click **Sign Up**
* Open your email inbox and click the verification link from Docker Hub

**Important:** Remember your Docker ID (username), as you will need it to name, tag, and push all your Docker images.

### 12.3 Understanding Docker Hub Repositories

A repository on Docker Hub is a collection of related Docker images, usually different versions (tags) of the same application.

For example, a repository named `johndoe/my-docker-webapp` can hold:
* `johndoe/my-docker-webapp:1.0`
* `johndoe/my-docker-webapp:1.1`
* `johndoe/my-docker-webapp:latest`

You can create repositories manually on the Docker Hub website, or Docker will automatically create a new repository the first time you push an image with a new name.

### 12.4 Docker Hub vs GitHub: Key Differences

Beginners often confuse GitHub and Docker Hub because both use terms like "repository," "push," and "pull." Here is how they differ:

| Feature | GitHub | Docker Hub |
| :--- | :--- | :--- |
| **What it stores** | Source code (HTML, CSS, JS, Dockerfile) | Built Docker images (packaged apps + OS) |
| **Primary Tool** | Git (`git push`, `git pull`) | Docker (`docker push`, `docker pull`) |
| **Purpose** | Version control & code collaboration | Distributing ready-to-run applications |
| **Who uses it** | Developers writing and reviewing code | Servers and CI/CD pipelines deploying apps |

---

## 13. Creating a Dockerfile for Your Web App

### 13.1 What is a Dockerfile

A `Dockerfile` is a plain text file (with no file extension) that contains a list of step-by-step instructions for Docker to assemble your application into a Docker image.

Think of a Dockerfile as a recipe, and the Docker image as the finished cake.

### 13.2 Choosing a Base Image

Every Dockerfile starts with a **base image**—a pre-built starting environment. Since our web app consists of static HTML, CSS, and JavaScript files, we need a lightweight web server to serve them.

We will use **`nginx:alpine`**:
* **Nginx** is a fast, industry-standard web server.
* **Alpine** is a minimal Linux distribution (only ~5MB), which makes our final image very small, fast to download, and less likely to contain security vulnerabilities.

### 13.3 Writing Your First Dockerfile

**Step 1: Create the Dockerfile**
* In Visual Studio Code, inside your `my-docker-webapp` folder, click the **New File** icon
* Name the file exactly `Dockerfile` (capital `D`, no `.txt` extension)

**Step 2: Add the instructions**
Copy and paste the following content into `Dockerfile`:

```dockerfile
# Use the official lightweight Nginx image as a base
FROM nginx:alpine

# Remove the default Nginx website files
RUN rm -rf /usr/share/nginx/html/*

# Copy our web application files into the Nginx web directory
COPY index.html /usr/share/nginx/html/
COPY style.css /usr/share/nginx/html/
COPY script.js /usr/share/nginx/html/

# Expose port 80 so Docker knows the container listens on this port
EXPOSE 80

# Start Nginx in the foreground when the container runs
CMD ["nginx", "-g", "daemon off;"]
```

**Step 3: Commit and push the Dockerfile to GitHub**

```bash
git add Dockerfile
git commit -m "Add Dockerfile for Nginx web app"
git push
```

### 13.4 Understanding Each Instruction

* `FROM nginx:alpine` — Downloads and uses the official Alpine-based Nginx image as the foundation.
* `RUN rm -rf /usr/share/nginx/html/*` — Runs a shell command during the build to clear out Nginx's default welcome page.
* `COPY ...` — Copies your local `index.html`, `style.css`, and `script.js` files into the container's web root folder.
* `EXPOSE 80` — Documents that the container listens on port 80 (standard HTTP port).
* `CMD ["nginx", "-g", "daemon off;"]` — Tells Docker to start the Nginx server and keep it running in the foreground so the container doesn't immediately exit.

---

## 14. Running Trivy Scans on Docker Images

### 14.1 Understanding Image Vulnerabilities

Even if your own HTML and JavaScript code is 100% bug-free, the underlying base image (`nginx:alpine`) contains operating system libraries and packages. Over time, security researchers discover vulnerabilities (CVEs) in these packages. Scanning your built Docker image ensures you don't accidentally ship an insecure container.

### 14.2 Running Trivy on Your Built Image

First, build your Docker image locally to test it:

```bash
docker build -t my-docker-webapp:test .
```

Now, run Trivy to scan the image:

```bash
trivy image my-docker-webapp:test
```

Trivy will analyze the image layers and print a summary table of any discovered vulnerabilities.

### 14.3 Interpreting Trivy Scan Results

Look at the output from Trivy:
* **`Total: 0 (UNKNOWN: 0, LOW: 0, MEDIUM: 0, HIGH: 0, CRITICAL: 0)`** — Great! Your image has no known vulnerabilities.
* If vulnerabilities appear, check the **SEVERITY** and **FIXED VERSION** columns. If a `FIXED VERSION` exists, updating your base image (e.g., running `docker pull nginx:alpine` to get the latest patched version) usually resolves it.

### 14.4 Setting Trivy Severity Thresholds

In a CI/CD pipeline, you want the build to **fail automatically** if serious vulnerabilities are found, while ignoring low-risk ones. You can do this using `--severity` and `--exit-code`:

```bash
trivy image --severity HIGH,CRITICAL --exit-code 1 my-docker-webapp:test
```

* `--severity HIGH,CRITICAL` — Only reports High and Critical vulnerabilities.
* `--exit-code 1` — Tells Trivy to return an error code (`1`) if any matching vulnerabilities are found. Jenkins sees this non-zero exit code and immediately stops the pipeline.

---

## 15. Building and Tagging Docker Images for Docker Hub

### 15.1 Understanding Docker Image Naming Convention

To push an image to Docker Hub, its name **must** follow this exact format:

```text
<dockerhub-username>/<repository-name>:<tag>
```

For example, if your Docker Hub username is `johndoe`:
* `johndoe/my-docker-webapp:latest`
* `johndoe/my-docker-webapp:v1.0`

If you omit your username, Docker assumes you are trying to push to the official Docker library, which will fail with an "access denied" error.

### 15.2 Building an Image with Docker Hub Username

You can build the image directly with the proper Docker Hub name (replace `YOUR-DOCKERHUB-USERNAME` with your actual Docker ID):

```bash
docker build -t YOUR-DOCKERHUB-USERNAME/my-docker-webapp:latest .
```

### 15.3 Tagging an Existing Image for Docker Hub

If you already built an image locally (like `my-docker-webapp:test`), you don't need to rebuild it. You can simply add a new tag to it:

```bash
docker tag my-docker-webapp:test YOUR-DOCKERHUB-USERNAME/my-docker-webapp:v1.0
```

### 15.4 Verifying Your Image Tags

Run the following command to see all Docker images stored on your computer:

```bash
docker images
```

You should see your image listed with your Docker Hub username under the `REPOSITORY` column and `latest` or `v1.0` under the `TAG` column.

---

## 16. Pushing Docker Images to Docker Hub

### 16.1 Logging into Docker Hub from Command Line

Before pushing an image, you must authenticate your terminal with Docker Hub:

```bash
docker login
```

* Enter your Docker Hub **Username**
* Enter your Docker Hub **Password** (or Access Token)
* You should see `Login Succeeded`

### 16.2 Pushing Your Image to Docker Hub

Upload your tagged image to Docker Hub:

```bash
docker push YOUR-DOCKERHUB-USERNAME/my-docker-webapp:latest
```

Docker uploads the image layers one by one. Because `nginx:alpine` is lightweight, this usually takes just a few seconds.

### 16.3 Verifying the Image is on Docker Hub

* Open your browser and go to https://hub.docker.com
* Log in and click on **Repositories**
* You should see `my-docker-webapp` listed
* Click on it and select the **Tags** tab to see your `latest` tag and its size

### 16.4 Understanding Public vs Private Repositories

* **Public Repository:** Anyone on the internet can pull (download) your image, but only you can push (upload) changes. Great for open-source projects and learning.
* **Private Repository:** Only you and authorized team members can pull or push images. Required for proprietary or company applications.

---

## 17. Configuring Jenkins to Push to Docker Hub

### 17.1 Adding Docker Hub Credentials to Jenkins

Never hardcode your Docker Hub password inside a Jenkinsfile. Instead, store it securely in Jenkins Credentials:

* On the Jenkins dashboard, click **Manage Jenkins**
* Click **Credentials**
* Under "Stores scoped to Jenkins", click **System** → **Global credentials (unrestricted)**
* Click **+ Add Credentials** (top right)
* Fill in the fields:
  * **Kind:** `Username with password`
  * **Username:** Your Docker Hub username
  * **Password:** Your Docker Hub password (or Docker Hub Personal Access Token)
  * **ID:** `dockerhub-credentials`
  * **Description:** `Docker Hub login credentials`
* Click **Create**

### 17.2 Modifying Jenkins Build Steps for Docker Hub

Since we are using a Jenkins Pipeline (`Jenkinsfile`), we will use the `withCredentials` block to securely inject our `dockerhub-credentials` into the build environment without exposing the password in console logs.

### 17.3 Adding Docker Login to Jenkins Job

Inside your pipeline script, logging into Docker Hub securely looks like this:

```groovy
withCredentials([usernamePassword(credentialsId: 'dockerhub-credentials', usernameVariable: 'DOCKER_USER', passwordVariable: 'DOCKER_PASS')]) {
    sh 'echo $DOCKER_PASS | docker login -u $DOCKER_USER --password-stdin'
}
```

Using `--password-stdin` is a security best practice that prevents your password from appearing in process lists or Jenkins logs.

### 17.4 Adding Docker Tag and Push Commands

Right after logging in, the pipeline tags the image with both the Jenkins build number (for version history) and `latest`, then pushes both to Docker Hub:

```groovy
sh "docker push ${DOCKER_USER}/my-docker-webapp:${BUILD_NUMBER}"
sh "docker push ${DOCKER_USER}/my-docker-webapp:latest"
```

---

## 18. Complete Jenkins Pipeline with Quality Gates

### 18.1 Creating a Complete Jenkins Pipeline Script

Now it is time to bring everything together into a single `Jenkinsfile`.

* In Visual Studio Code, create a new file in your `my-docker-webapp` folder named `Jenkinsfile` (no file extension)
* Copy and paste the complete pipeline script below (replace `YOUR-DOCKERHUB-USERNAME` with your actual Docker Hub username):

```groovy
pipeline {
    agent any

    environment {
        DOCKER_IMAGE = "YOUR-DOCKERHUB-USERNAME/my-docker-webapp"
        SCANNER_HOME = tool 'SonarQubeScanner'
    }

    stages {
        stage('1. Checkout Code') {
            steps {
                git branch: 'main', url: 'https://github.com/YOUR-USERNAME/my-docker-webapp.git'
            }
        }

        stage('2. SonarQube Code Scan') {
            steps {
                withSonarQubeEnv('SonarQubeLocal') {
                    sh "${SCANNER_HOME}/bin/sonar-scanner"
                }
            }
        }

        stage('3. SonarQube Quality Gate') {
            steps {
                timeout(time: 5, unit: 'MINUTES') {
                    waitForQualityGate abortPipeline: true
                }
            }
        }

        stage('4. Build Docker Image') {
            steps {
                sh "docker build -t ${DOCKER_IMAGE}:${BUILD_NUMBER} ."
                sh "docker tag ${DOCKER_IMAGE}:${BUILD_NUMBER} ${DOCKER_IMAGE}:latest"
            }
        }

        stage('5. Trivy Image Security Scan') {
            steps {
                sh "trivy image --severity HIGH,CRITICAL --exit-code 1 ${DOCKER_IMAGE}:${BUILD_NUMBER}"
            }
        }

        stage('6. Push to Docker Hub') {
            steps {
                withCredentials([usernamePassword(credentialsId: 'dockerhub-credentials', usernameVariable: 'DOCKER_USER', passwordVariable: 'DOCKER_PASS')]) {
                    sh 'echo $DOCKER_PASS | docker login -u $DOCKER_USER --password-stdin'
                    sh "docker push ${DOCKER_IMAGE}:${BUILD_NUMBER}"
                    sh "docker push ${DOCKER_IMAGE}:latest"
                }
            }
        }

        stage('7. Deploy Container') {
            steps {
                sh 'docker stop my-webapp-container || true'
                sh 'docker rm my-webapp-container || true'
                sh "docker pull ${DOCKER_IMAGE}:latest"
                sh "docker run -d --name my-webapp-container -p 8081:80 ${DOCKER_IMAGE}:latest"
            }
        }
    }

    post {
        always {
            sh 'docker logout'
        }
        success {
            echo 'Pipeline succeeded! Your secure web app is deployed at http://localhost:8081'
        }
        failure {
            echo 'Pipeline failed! Check SonarQube or Trivy scan logs for details.'
        }
    }
}
```

*(Note: We use port `8081` for the web app container because Jenkins is already using port `8080` on your computer.)*

Commit and push the `Jenkinsfile` to GitHub:

```bash
git add Jenkinsfile
git commit -m "Add complete CI/CD Jenkinsfile with SonarQube and Trivy"
git push
```

### 18.2 Understanding the Pipeline Stages

1. **Checkout Code:** Downloads the latest code from your GitHub repository.
2. **SonarQube Code Scan:** Runs `sonar-scanner` to analyze HTML, CSS, and JS quality.
3. **SonarQube Quality Gate:** Pauses and checks if SonarQube approved the code.
4. **Build Docker Image:** Builds the container image using your `Dockerfile`.
5. **Trivy Image Security Scan:** Scans the newly built image for High/Critical CVEs.
6. **Push to Docker Hub:** Logs in securely and uploads the verified image to Docker Hub.
7. **Deploy Container:** Stops any old container, pulls the fresh image, and starts the new container.

### 18.3 Adding SonarQube Quality Gate Check

In Stage 3, `waitForQualityGate abortPipeline: true` tells Jenkins to wait for SonarQube's verdict. If the Quality Gate status is `ERROR`, Jenkins immediately aborts the pipeline so bad code is never built into a Docker image.

*(Tip: For `waitForQualityGate` to receive the status automatically, configure a Webhook in SonarQube under **Administration → Configuration → Webhooks** pointing to `http://localhost:8080/sonarqube-webhook/`.)*

### 18.4 Adding Trivy Vulnerability Gate Check

In Stage 5, `trivy image --severity HIGH,CRITICAL --exit-code 1` acts as your security gate. If Trivy detects any High or Critical vulnerability, it exits with code `1`, causing Jenkins to stop the pipeline before the image can be pushed to Docker Hub or deployed.

### 18.5 Running the Pipeline Build

* Open Jenkins at http://localhost:8080
* Click on your job `my-docker-webapp-scan-build-deploy`
* Click **Build Now** in the left sidebar
* Watch the **Stage View** turn green stage by stage
* Click on the build number (e.g., `#1`) → **Console Output** to see detailed logs
* Once complete, open your browser and visit http://localhost:8081 to see your live web app!

---

## 19. Deploying from Docker Hub

To prove that your application can run anywhere directly from Docker Hub without needing the source code, test pulling and running it manually.

### 19.1 Removing Local Images to Test Pull

First, stop and remove the running container and delete the local image:

```bash
docker stop my-webapp-container
docker rm my-webapp-container
docker rmi YOUR-DOCKERHUB-USERNAME/my-docker-webapp:latest
```

### 19.2 Pulling Your Image from Docker Hub

Download the image fresh from Docker Hub:

```bash
docker pull YOUR-DOCKERHUB-USERNAME/my-docker-webapp:latest
```

### 19.3 Running a Container from Docker Hub Image

Start a new container from the downloaded image:

```bash
docker run -d --name my-webapp-container -p 8081:80 YOUR-DOCKERHUB-USERNAME/my-docker-webapp:latest
```

Open http://localhost:8081 in your browser. Your interactive web app is live!

### 19.4 Sharing Your Docker Hub Image with Others

Anyone with Docker installed can now run your web app with a single command—without installing Git, VS Code, or downloading your source code:

```bash
docker run -d -p 8081:80 YOUR-DOCKERHUB-USERNAME/my-docker-webapp:latest
```

---

## 20. Managing Docker Hub Images

### 20.1 Listing Images on Docker Hub

Log into https://hub.docker.com and click **Repositories** to view all your uploaded images, pull counts, and last updated timestamps.

### 20.2 Adding Image Tags (Versioning)

Using specific version tags (like `v1.0`, `v1.1`, `v2.0`) alongside `latest` allows you to roll back easily if a new release has a problem:

```bash
docker tag YOUR-DOCKERHUB-USERNAME/my-docker-webapp:latest YOUR-DOCKERHUB-USERNAME/my-docker-webapp:v1.0
docker push YOUR-DOCKERHUB-USERNAME/my-docker-webapp:v1.0
```

### 20.3 Deleting Images from Docker Hub

* Go to your repository on Docker Hub
* Click the **Tags** tab
* Check the box next to the tag you want to remove
* Click **Action → Delete**
* To delete the entire repository, go to **Settings → Delete Repository**

### 20.4 Understanding Docker Hub Free Tier Limits

Docker Hub's free Personal plan includes:
* **Unlimited** public repositories
* **1** private repository
* **Pull rate limits:** 100 pulls per 6 hours for anonymous (unauthenticated) users, and 200 pulls per 6 hours for authenticated free accounts. Always use `docker login` in your CI/CD pipelines to get the higher limit.

---

## 21. Complete Workflow Summary

### 21.1 Step-by-Step Command Reference

Here is a quick cheat sheet of all the key commands used in this guide:

**Git & GitHub:**
```bash
git init                                    # Initialize local repo
git status                                  # Check modified files
git add .                                   # Stage all files
git commit -m "Your message"                # Save snapshot
git push -u origin main                     # Upload to GitHub
```

**Docker:**
```bash
docker build -t user/app:latest .           # Build image from Dockerfile
docker images                               # List local images
docker login                                # Log into Docker Hub
docker push user/app:latest                 # Upload image to Docker Hub
docker pull user/app:latest                 # Download image from Docker Hub
docker run -d --name app -p 8081:80 user/app:latest  # Run container
docker ps                                   # List running containers
docker stop app && docker rm app            # Stop and remove container
```

**SonarQube & Trivy:**
```bash
# Start SonarQube locally
docker run -d --name sonarqube -p 9000:9000 -e SONAR_ES_BOOTSTRAP_CHECKS_DISABLE=true sonarqube:lts-community

# Scan Docker image with Trivy
trivy image --severity HIGH,CRITICAL --exit-code 1 user/app:latest
```

### 21.2 Troubleshooting Common Issues

* **Permission denied while trying to connect to the Docker daemon (Linux):**
  Add the `jenkins` user to the `docker` group and restart Jenkins:
  ```bash
  sudo usermod -aG docker jenkins
  sudo systemctl restart jenkins
  ```
* **Port already in use (e.g., port 8080 or 8081):**
  Change the host port in `docker run -p <NEW_PORT>:80` (for example, `-p 8082:80`).
* **SonarQube container exits immediately:**
  Ensure Docker Desktop has at least 2GB–4GB of RAM allocated in Docker Desktop Settings → Resources.
* **Jenkins cannot find `trivy` or `docker`:**
  Verify that both tools are installed on the same machine running Jenkins and are available in the system `PATH`.

### 21.3 What To Do Next

Congratulations! You have built a complete, production-style DevSecOps CI/CD pipeline. To take your skills to the next level, consider exploring:

* **GitHub Webhooks:** Trigger Jenkins builds instantaneously on `git push` instead of polling every minute.
* **Docker Compose:** Run multi-container applications (e.g., frontend + backend + database) together.
* **Kubernetes:** Deploy and automatically scale your Docker Hub images across a cluster of servers.
* **Automated Testing:** Add unit tests (e.g., Jest for JavaScript) into your Jenkins pipeline to increase your SonarQube code coverage score.