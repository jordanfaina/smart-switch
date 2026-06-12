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