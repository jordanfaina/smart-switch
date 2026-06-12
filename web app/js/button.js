async function toggleLight()
{
    await fetch(
        "http://192.168.0.57:5000/toggle",
        {
            method: "POST"
        }
    );
}