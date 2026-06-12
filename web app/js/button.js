async function toggleLight()
{
    try
    {
        const response = await fetch(
            "http://192.168.0.57:5000/toggle",
            {
                method: "POST"
            }
        );

        console.log("Status:", response.status);
    }
    catch(error)
    {
        console.error(error);
    }
}