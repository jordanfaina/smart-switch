// JavaScript for controlling the light button and updating the UI based on backend state
async function toggleLight() {
    console.log("BUTTON CLICKED");

    try {
        const res = await fetch("http://192.168.0.57:5000/toggle", {
            method: "POST"
        });

        console.log("Request status:", res.status);
    } catch (err) {
        console.error("Fetch failed:", err);
        return; // stop UI update if backend fails
    }

    const button = document.getElementById("lightButton");
    const bulbIcon = document.getElementById("bulbIcon");

    // Toggle button state in UI immediately for responsiveness
    button.classList.toggle("off");

    // Update bulb icon based on new state of the button
    bulbIcon.src = button.classList.contains("off")
        ? "images/bulb-off.png"
        : "images/bulb.png";
}

// Base URL for backend API. This is the IP address of the machine running the Flask server (in this case, the local IP of the Raspberry Pi).
const API_BASE = "http://192.168.0.57:5000";

// Update UI from real device state
function updateUI(data) {
    const button = document.getElementById("lightButton");
    const bulbIcon = document.getElementById("bulbIcon");

    // Update button and icon based on the light state received from the backend
    if (data.light_state) {
        button.classList.remove("off");
        bulbIcon.src = "images/bulb.png";
    } else {
        button.classList.add("off");
        bulbIcon.src = "images/bulb-off.png";
    }
}

// Poll backend for latest state and update UI accordingly
async function pollState() {
    try {
        // Fetch the latest state from the backend
        const res = await fetch(`${API_BASE}/state`);
        const data = await res.json();

        updateUI(data);
    } catch (err) {
        // Log error but don't update UI if fetch fails
        console.error("State fetch failed:", err);
    }
}

// Run every 500ms
setInterval(pollState, 500);

// Run once on load
pollState();