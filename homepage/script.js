// Wait for the DOM to load
document.addEventListener('DOMContentLoaded', function() {

    // Select the button
    let button = document.querySelector('#greetBtn');

    // Add event listener
    button.addEventListener('click', function() {
        let feedback = document.querySelector('#feedback');
        feedback.innerHTML = "Thanks for reaching out, Nishant will get back to you!";
        alert("Hello sent!");
    });
});
