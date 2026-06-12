function toggleLight() {
    const button = document.getElementById("lightButton");
    const bulbIcon = document.getElementById("bulbIcon");

    button.classList.toggle("off");

    bulbIcon.src = button.classList.contains("off")
        ? "images/bulb-off.png"
        : "images/bulb.png";
}