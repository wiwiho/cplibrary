#pragma once

auto ifloor(std::integral auto a, std::integral auto b){
    return a / b - (a % b && (a < 0) ^ (b < 0));
}
auto iceil(std::integral auto a, std::integral auto b){
    return a / b + (a % b && (a < 0) ^ (b > 0));
}
