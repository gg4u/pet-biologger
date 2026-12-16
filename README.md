# Pet biologger

# Troubleshooting
## Wifi Connectivity
If you are testing the camera with the phone, turn off the mobile data.
The ESP32 creates a local Wi-Fi network but does not provide internet access. 
When the iPhone detects this, it may prioritise cellular data for network traffic, and you get a "too long response" error.
