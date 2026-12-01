# 🚀 Lab Assignment 10 — My GitHub Portfolio

You have built 9 labs of data structures and algorithms in C++. Today you turn them into a **portfolio website** that you can put on your CV:

```text
https://YOUR-USERNAME.github.io
```

Your lab repositories are **private** and belong to the course organization, so nobody else can see them, and you cannot make them public. Instead, you copy your code into **your own public repository** and GitHub turns it into a website for free (**GitHub Pages**).

**Grading:** paste the link of your site into `PORTFOLIO.md` in *this* repository and push → **100 / 100** (see Releases).

---

## Step 1 — Create your website repository (2 min)

1. Go to **github.com → + (top right) → New repository**.
2. **Owner:** your own account (NOT the course organization).
3. **Repository name:** exactly `YOUR-USERNAME.github.io`
   (for example, if your username is `aylin-k`, the name is `aylin-k.github.io`).
4. Choose **Public**, tick **Add a README file**, and click **Create repository**.

## Step 2 — Download your labs (10 min)

1. Open **github.com/Bahcesehir-University-26-27**. You only see **your own** lab repositories.
2. For each lab: open it → green **Code** button → **Download ZIP** → extract it.
3. In every extracted folder, **delete** these if you see them (they belong to the grading system):
   * the `.github` folder
   * `.classroom50.yaml`
   * build files: `main`, `main.exe`, `grader`, `grader.exe`, `*.o`
4. Rename the folders like this (they must match the links in your page):

```text
labs/
├── lab01-git-introduction/
├── lab02-functions-arrays/
├── lab03-complexity-analysis/
├── lab04-array-list/
├── lab05-linked-list/
├── lab06-array-linked-list-recursion/
├── lab07-stacks-queues/
├── lab08-searching-hashing/
└── lab09-sorting/
```

> Did not finish a lab? It is your portfolio: fix it first, or leave it out and delete its row in `index.md`.

## Step 3 — Upload your labs (5 min)

In your `YOUR-USERNAME.github.io` repository: **Add file → Upload files**, and **drag the whole `labs` folder** onto the page. Click **Commit changes**.

<details>
<summary>Prefer the terminal? (git)</summary>

```bash
git clone https://github.com/YOUR-USERNAME/YOUR-USERNAME.github.io.git
cd YOUR-USERNAME.github.io
mkdir labs
# for each lab (repository names: see github.com/Bahcesehir-University-26-27):
git clone https://github.com/Bahcesehir-University-26-27/<lab-repo-name>.git labs/lab04-array-list
rm -rf labs/lab04-array-list/.git labs/lab04-array-list/.github labs/lab04-array-list/.classroom50.yaml
# ... repeat for the other labs, then:
git add .
git commit -m "Add my CMP2003 labs"
git push
```
On Windows PowerShell, delete a folder with `Remove-Item -Recurse -Force <folder>`.
</details>

## Step 4 — Build your page (15 min)

1. Upload the two files from the `site-template` folder of **this** repository (`index.md` and `_config.yml`) to your `YOUR-USERNAME.github.io` repository.
2. Click `index.md` → ✏️ (edit) and replace:
   * every `YOUR-USERNAME` with your GitHub username,
   * `YOUR NAME`, your LinkedIn and e-mail (or delete them),
   * the **"What I built"** column, in your own words,
   * the **"My favorite lab"** section.
3. **Commit changes.**

## Step 5 — Turn on GitHub Pages and check (3 min)

1. In your repository: **Settings → Pages**.
2. **Source:** *Deploy from a branch*, **Branch:** `main`, folder `/ (root)` → **Save**.
3. Wait 1–2 minutes (see the **Actions** tab), then open `https://YOUR-USERNAME.github.io`.
4. Click every **view** link: each one must open your lab code.

## Step 6 — Submit (1 min)

In **this** repository, edit `PORTFOLIO.md`: replace `PASTE YOUR LINK HERE` with your link, for example

```text
https://aylin-k.github.io
```

Commit and push. A minute later your score appears under **Releases**: **100 / 100**.

---

## ⭐ Bonus (not graded, but recruiters love it)

* **Profile README:** create a public repository named exactly `YOUR-USERNAME` (same as your username) with a README. It appears at the top of your GitHub profile. Put a short intro and a link to your portfolio there.
* **Pin** your `YOUR-USERNAME.github.io` repository on your profile (Profile → *Customize your pins*).
* Add a screenshot or the output of `make run` to each lab's README.

## ❓ Problems

| Problem | Fix |
|---|---|
| The site shows 404 | The repository name must be exactly `YOUR-USERNAME.github.io` and Pages must be on `main` / root. Wait 2 minutes. |
| The page has no colors | `_config.yml` is missing or not in the root folder. |
| A **view** link is 404 | The folder name under `labs/` does not match the link. Rename the folder or fix the link. |
| Red ❌ in the Actions tab of my site | You copied a `.github` folder from a lab. Delete it. |
| Releases shows 0 | `PORTFOLIO.md` must contain your `https://....github.io` link. |
