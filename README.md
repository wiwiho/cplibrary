# WiwiHo's Competitive Programming Library

This is a competitive programming library. All header files assume `#include <cassert>` and `#include <bits/stdc++.h>` (note that `<cassert>` has not been included in `<bits/stdc++.h>` since g++-16), but do not assume `using namespace std`. `Basic/template.cpp` is the default code I use in every submission, but all header files should work without any aliases or functions in it. Some headers in the library require at least C++23, and most headers require at least C++20. I have not verified the minimum required `g++` version. All tests are run with `g++-16`.

The design and implementation in the library are inspired by (or maybe copied from) many other libraries, including:

- [`ideograph_advantage` / `fruit_advantages` codebook](https://github.com/wiwiho/ideograph_advantage) (which referenced codebooks from [8BQube](https://8bqu.be/), [ckiseki](https://github.com/OmeletWithoutEgg/ckiseki), [JAW](https://github.com/wangyenjen/JAW-codebook), ... Thanks to all teams from NTU.)
- [baluteshih's cplibrary](https://baluteshih.github.io/cplibrary/)
- [AtCoder Library](https://github.com/atcoder/ac-library/tree/master)

The library (including the documents) is released under CC0 1.0. Feel free to use, copy, or do anything with it.

About AI usage: Some of the code and documents in the library are written by generative AI. I design the features and structure of the library. Since commit `87910cdc`, any commit with AI collaboration mentions it in the commit message. Any AI-generated code is pushed to this repository before it is used in any contest, and before the contest starts. Be careful when using the library in contests that prohibit any AI-generated code, even code pre-written before the contest (though I don't know which contests do so). `AGENTS.md` contains some instructions for AI. One may also use it as a style guide.

The library uses [verification-helper](https://github.com/online-judge-tools/verification-helper) for testing and a custom website for generating document pages. See <https://owo.wiwiho.me/cplibrary/> for the website.

With verification-helper, use the following command to get the bundled cpp file:

```sh
oj-bundle -I <repo-root> <your cpp file>
```
