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

    button.classList.toggle("off");

    bulbIcon.src = button.classList.contains("off")
        ? "images/bulb-off.png"
        : "images/bulb.png";
}

const API_BASE = "http://192.168.0.57:5000";

// Update UI from real device state
function updateUI(data) {
    const button = document.getElementById("lightButton");
    const bulbIcon = document.getElementById("bulbIcon");

    if (data.light_state) {
        button.classList.remove("off");
        bulbIcon.src = "images/bulb.png";
    } else {
        button.classList.add("off");
        bulbIcon.src = "images/bulb-off.png";
    }
}

// Poll backend for latest state
async function pollState() {
    try {
        const res = await fetch(`${API_BASE}/state`);
        const data = await res.json();

        updateUI(data);
    } catch (err) {
        console.error("State fetch failed:", err);
    }
}

// Run every 500ms
setInterval(pollState, 500);

// Run once on load
pollState();