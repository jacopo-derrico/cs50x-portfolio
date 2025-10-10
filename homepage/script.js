document.addEventListener('DOMContentLoaded', function(){

    let animalInput = document.getElementById("animalGuess");
    let animalSubmit = document.getElementById("animalSubmit");
    let modalTitle = document.querySelector(".modal-title");
    let modalFeedback = document.querySelector(".feedback-modal");
    let modalButton = document.getElementById("modal-button");
    let modalBody = document.querySelector(".modal-body");

    const img = document.createElement("img");

    animalSubmit.addEventListener("click", function() {
        if(animalInput.value.toLowerCase() == "dog") {
            modalTitle.innerHTML = "Correct!!";
            modalFeedback.innerHTML = "Yes, dogs are my favorite animals, check how cute this one is:";
            modalButton.innerHTML = "Yaayy";

            let randomImg = Math.floor(Math.random() * 5) + 1;
            img.src = `/imgs/dog_${randomImg}.webp`;
            modalBody.appendChild(img);
        } else if(animalInput.value == ""){
            modalTitle.innerHTML = "Come on";
            modalFeedback.innerHTML = "Man, you gotta type something";
            modalButton.innerHTML = "I'll write something";

            img.src = `/imgs/wrong.webp`;
            modalBody.appendChild(img);
        } else {
            modalTitle.innerHTML = "Nope :(";
            modalFeedback.innerHTML = "Incorrect, try again, this is a hint: woof!";
            modalButton.innerHTML = "Try again";

            img.src = `/imgs/wrong.webp`;
            modalBody.appendChild(img);
        }
    })
})
