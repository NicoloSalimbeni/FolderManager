# FolderManager

A lightweight read-only C++ folder manager for fast partial-name searches on large directory structures.

This project was born from a very common problem in high energy physics analysis: navigating huge shared datasets with strict naming conventions.

The library provides two simple classes:

- `Folder`
- `File`

that allow fast and convenient searches using partial string matching instead of exact filenames.

---

# Motivation

In many HEP workflows we work with large shared storage areas containing thousands of files and directories.

To make these datasets human-readable, we usually adopt strict naming conventions for both folders and files.

Example:

```bash
/data
├── bbyy_output_ntuples_Run2_v9/
└── bbyy_output_ntuples_Run3_v9/
```

Inside a dataset folder:

```bash
/data/bbyy_output_ntuples_Run2_v9/

bbHyy_345315_mc20a_fullsim.root
bbHyy_345315_mc20d_fullsim.root
bbHyy_345315_mc20e_fullsim.root

data_0_data15_data.root
data_0_data16_data.root
data_0_data17_data.root
data_0_data18_data.root

ggFHHbbyy_kl0_603558_mc20a_fastsim.root
ggFHHbbyy_kl0_603558_mc20d_fastsim.root
ggFHHbbyy_kl0_603558_mc20e_fastsim.root

.....
```

and for Run 3:

```bash
/data/bbyy_output_ntuples_Run3_v9/

bbHyy_601710_mc23a_fullsim.root
bbHyy_601710_mc23d_fullsim.root
bbHyy_601710_mc23e_fullsim.root

data_0_data22_data.root
data_0_data23_data.root
data_0_data24_data.root

ggFHHbbyy_kl10_603696_mc23a_fastsim.root
ggFHHbbyy_kl10_603696_mc23d_fastsim.root
ggFHHbbyy_kl10_603696_mc23e_fastsim.root

.....
```

Most analyses only care about *patterns* in filenames:

- all data files,
- all Monte Carlo samples,
- all full simulations,
- all Run 3 datasets,
- etc.

This library simplifies those searches.

---

# Features

- Read-only filesystem navigation
- Partial string matching
- Composite searches using multiple substrings
- Recursive search support
- Lightweight and dependency-free
- Simple API

---

# Example Usage

## Find all data files

```cpp
Folder folder("/data");

std::vector<File*> dataFiles = folder.findFiles("data_", true);

for (auto file : dataFiles)
{
    std::cout << file->getFullPath() << std::endl;
}
```

---

## Find the Run 3 folder

```cpp
Folder folder("/data");

Folder* run3 = folder.findFolder("Run3");
```

---

## Find all Run 3 full simulations

```cpp
Folder folder("/data");

Folder* run3 = folder.findFolder("Run3");

std::vector<File*> simulations = run3->findFilesComposite({"bbHyy", "mc", "fullsim"});
```

This matches every file whose name contains all the provided substrings.

---

# Why Partial Matching?

The main goal of this project is to avoid exact filename searches when possible.

Instead of writing:

```cpp
Folder folder("/data");

File* mc23a = folder.findFile("ggFHHbbyy_kl10_603696_mc23a_fastsim.root");
File* mc23d = folder.findFile("ggFHHbbyy_kl10_603696_mc23d_fastsim.root");
File* mc23e = folder.findFile("ggFHHbbyy_kl10_603696_mc23e_fastsim.root");
```

you can simply search for the relevant keywords:

```cpp
Folder folder("/data");

std::vector<File*> mc23 = folder.findFilesComposite({"ggFHHbbyy", "mc23", "fastsim"});
```

This is usually enough to uniquely identify datasets while keeping the code clean and readable.

# Notes

- `findFile()` and `findFolder()` throw an exception if the number of matches is different from 1.
- Searches are based on substring matching.
- Recursive search is optional and disabled by default.
- The library is read-only and does not modify the filesystem.

---

# Requirements

- C++17 or newer
- Linux/Unix environment
- `find` and `realpath` available in the shell

# License

MIT License
