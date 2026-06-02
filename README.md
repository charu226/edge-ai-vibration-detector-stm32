

This project implements a real-time vibration monitoring system on a microcontroller using a TinyML model. The system reads vibration data from an accelerometer, extracts statistical features, runs a neural network directly on the STM32, and classifies the machine state.

The goal of this project was to build a complete edge pipeline:

Sensor → Feature Extraction → Neural Network → Adaptive Monitoring

All processing and inference are performed on-device (no cloud dependency).

________________________________________

Hardware

- STM32 Nucleo F401RE 
- ADXL345 Accelerometer (I2C) 
- Small DC motor (used as vibration source) 

The accelerometer is mounted near or directly on the motor to capture vibration patterns.

________________________________________

Demonstration Setup

The neural network was trained using a public bearing fault dataset, while the physical setup uses a small DC motor to generate controlled vibration signals.

The motor is used to simulate different vibration conditions:

- Low vibration (idle or isolated) 
- Increased vibration (direct contact or disturbance) 

This setup demonstrates how changes in vibration patterns affect feature extraction and model inference.

In this configuration, the system behaves as a **vibration-based anomaly detector**. 
In a real deployment, the model would be trained using vibration data collected from the specific machine being monitored, enabling true fault classification.
________________________________________

System Overview

The firmware periodically wakes up, samples vibration data, extracts features, and determines whether the system behavior appears normal or abnormal.

Processing Pipeline:

RTC Wake 
↓ 
Collect vibration window (512 samples @ 800 Hz) 
↓ 
Feature Extraction 
- RMS 
- Variance 
- Peak 
- Crest Factor 
↓ 
Cheap Gate (skip ML if vibration energy is very low) 
↓ 
TinyML Neural Network Inference 
↓ 
Probability Smoothing 
↓ 
Machine Health Decision 
↓ 
Adaptive Monitoring Interval 

________________________________________

Model

The model is a lightweight neural network optimized for microcontroller deployment.

Input Features:
[RMS, Variance, Peak, Crest Factor]

Architecture:
Input(4) 
↓ 
Dense(8) + ReLU 
↓ 
Dense(1) + Sigmoid 

Output:
P ≈ 0 → healthy 
P ≈ 1 → fault-like vibration 

________________________________________

Edge Optimizations:

Cheap Gate
If vibration energy is very low, the neural network is skipped:
if rms < threshold → skip ML

Probability Smoothing:
Reduces false spikes using an exponential filter:
P_filtered = 0.8 * P_filtered + 0.2 * P

Adaptive Monitoring:

The system adjusts wake frequency based on machine condition:

- Healthy → ~10 sec  
- Suspicious → ~4 sec  
- Fault → ~1 sec  

This reduces power consumption while maintaining responsiveness.

________________________________________

Example Output

Normal condition:
RTC WAKE
RMS:369 VAR:136 PEAK:784 CREST:212
NN PROB:2
STATE:NORMAL

Abnormal vibration:
RTC WAKE
RMS:912 VAR:833 PEAK:2035 CREST:222
NN PROB:1000
STATE:FAULT
(Values scaled ×1000 for readability)
________________________________________

Observations

- Clear separation observed between low and high vibration states  
- RMS, variance, and peak values show strong distinction across conditions  
- Crest factor showed limited variation in this setup  
- Reliable detection of vibration anomalies under controlled conditions  

________________________________________

Engineering Challenges

- Mechanical vibration introduced noise affecting sensor readings  
- I2C communication instability under high vibration conditions  
- Required stable mounting and isolation for consistent measurements  
- Ensured reliable 800 Hz sampling using timer interrupts  

________________________________________

Model Performance

- Trained on a public bearing fault dataset  
- Achieved near-perfect classification on test data 
- Real-world performance varies due to domain mismatch (motor vs dataset)  

________________________________________

Limitations

- Model not trained on actual motor data (domain gap)  
- Only time-domain features used (no frequency analysis)  
- Limited fault simulation (manual disturbance)  
- No long-term validation on real industrial machinery  

________________________________________
