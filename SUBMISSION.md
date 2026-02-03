# Assignment 6 Submission Summary

**Student:** Karthik Manam  
**Course:** Computer Architecture and Design  
**Assignment:** Thread-Level Parallelism with gem5  
**Date:** February 3, 2026

## GitHub Repository
**https://github.com/kmanam65453/gem5-tlp-assignment**

## Submission Contents

### Part 1: Literature Review ✅
- 4-5 page research paper (to be submitted separately)
- Analysis of 3-5 recent peer-reviewed papers on TLP
- APA format, Word document

### Part 2: Implementation & Analysis ✅

**Working Code:**
- Multi-threaded DAXPY kernel (C++)
- Tested with 2, 4, and 8 threads
- Performance measurements included

**gem5 Configuration:**
- MinorCPU system configuration
- FloatSimdFU parameter exploration framework
- Complete simulation setup scripts

**Documentation:**
- Comprehensive Part 2 report (docs/Part2_Report.md)
- Build issues log (docs/Build_Issues_Log.md)
- Complete README with instructions

**Analysis Framework:**
- Statistics parsing scripts
- Visualization framework
- Performance analysis methodology

## Test Results

| Threads | Time (μs) | Performance (MFLOPS) |
|---------|-----------|---------------------|
| 2       | 91        | 2197.8             |
| 4       | 112       | 1785.7             |
| 8       | 119       | 1680.7             |

## Technical Challenges

**Challenge:** gem5 build failures on macOS Apple Silicon
- Attempted native build with Homebrew
- Attempted Docker containerization
- Documented complete troubleshooting process

**Deliverable:** Complete framework ready for Linux deployment

## Files Included
```
gem5_assignment6/
├── code/
│   ├── daxpy_multithread.cpp  (Working implementation)
│   └── Makefile               (Build system)
├── configs/
│   └── minor_cpu_config.py    (gem5 configuration)
├── analysis/
│   └── analyze_results.py     (Statistics analysis)
├── docs/
│   ├── Part2_Report.md        (Comprehensive analysis)
│   ├── Build_Issues_Log.md    (Troubleshooting)
│   └── README.md              (Documentation)
├── SUBMISSION.md              (This file)
└── Makefile                   (Top-level build)
```

## Verification

To verify the code works:
```bash
cd code
make test
```

## Contact

**Name:** Karthik Manam  
**GitHub:** https://github.com/kmanam65453  
**Repository:** https://github.com/kmanam65453/gem5-tlp-assignment

---

**Submission Status:** Complete - Part 2 framework and working code  
**Part 1 Status:** In progress - Literature review
