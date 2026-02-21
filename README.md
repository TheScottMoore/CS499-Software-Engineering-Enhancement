# CS499-Software-Engineering-Enhancement
Enhancement for Software Engineering category for CS Capstone

This artifact was originally developed for CS-340: Client/Server Development. The application was written in Python and connected to a MongoDB database to manage records for trained rescue animals sourced from animal shelters. The original purpose of this project within CS-340 was to demonstrate the ability to link the front-end and back-end components into a working web application.

This enhancement primarily centered around converting the Python data transfer layer module into C++. By accomplishing this, the efficiency of executing the CRUD functions within the module is significantly increase especially at scale, due to the reduced overhead of not having an interpreter. The other objective was to set up the algorithms and data structures enhancement to use C++ libraries and cache memory management to furhter optimize the web application. Also introduced into the application was error handling and input validation, which serves as some basic protection from unexpected behavior, but also enhanced maintainability as compile time and runtime errors will be named and easier to identify.

Updated CRUD Operations in C++

<img width="844" height="248" alt="05a04d8d-230d-4ce2-94e3-317a837d7d93" src="https://github.com/user-attachments/assets/da1fda82-c943-4e3b-b1a1-4e15ee05fc75" />
<img width="847" height="319" alt="f016bd7d-d844-4dc4-90da-30266222ecc3" src="https://github.com/user-attachments/assets/f89a5199-a4f1-4136-af8b-3c5f99faf421" />
<img width="846" height="458" alt="007c2555-653d-4272-8e3c-a34adc4ff290" src="https://github.com/user-attachments/assets/c5299138-c609-4057-9c7d-0f91c0e3ae20" />
<img width="852" height="307" alt="6719f704-8f7c-44bd-bf8e-c20c76ba4a83" src="https://github.com/user-attachments/assets/89b564b4-9ec6-4c85-b204-a14e9d1439db" />

Example of Error Handling (For Empty Filter Runtime Error)

<img width="787" height="52" alt="bd7ab74f-9c5f-4946-96e6-27012313d00a" src="https://github.com/user-attachments/assets/58ef4c0b-046c-4fbd-8b49-886a58023017" />

