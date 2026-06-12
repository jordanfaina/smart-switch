async function toggleLight()
{
    await fetch("/toggle", {
        method: "POST"
    });
}