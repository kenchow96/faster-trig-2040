# Faster-Trig-2040

[![MIT License](https://img.shields.io/badge/license-MIT-blue)](#license)

## Overview

A blazing fast trigonometric library for the RP2040, optimized for speed.

## Description

This library provides highly optimized sin() and cos() functions for the Raspberry Pi Pico (RP2040) using the Earle Philhower Arduino core. It leverages the RP2040's hardware interpolator and fixed-point arithmetic to achieve maximum performance, as outlined in the research.

## Results

The fixed point functions are more than 5 times quicker

| Function       | Cycles        |
| -------------- | ------------- |
| sin()/sinf()   | 889           |
| fast_sin()     | 695           |
| fast_sin_q16() | 154           |
| cos()/cosf()   | 899           |
| fast_cos()     | 566           |
| fast_cos_q16() | 177           |
