export type Job = {
    role: string;
    org: string;
    dates: string;
    kind: string;
    summary: string;
    bullets: string[];
    tags?: string[];
};

export const experienceIntro =
    "Robot fleet integration, then a Windows meeting app, both at CBM";

export const jobs: Job[] = [
    {
        role: "Application Developer Intern",
        org: "CBM Pte Ltd",
        dates: "Mar - Aug 2026",
        kind: "Internship",
        summary:
            "Connected the company's existing task management system to Open-RMF. Tasks travel over MQTT to robots in a Gazebo simulation, which carry them out and report progress back.",
        bullets: [
            "Built the webhook where the company's work-order system sends new jobs: it checks each one and posts it to an MQTT broker.",
            "With the team, built the bridge on the robot side that picks those jobs up, runs them as Open-RMF tasks and reports progress back.",
            "Drew custom building maps in traffic-editor for the robots to work in, tested in Gazebo simulation.",
            "Co-wrote the team's handover guide: how to set up, run and extend the system.",
        ],
        tags: ["ROS 2 Humble", "Open-RMF", "Gazebo", "MQTT"],
    },
    {
        role: "Short-term contract",
        org: "CBM Pte Ltd",
        dates: "Aug - Oct 2026",
        kind: "Contract",
        summary:
            "Built a Windows meeting note-taker with one teammate, on top of the open-source TalkTrack app. It transcribes and summarises meetings on the computer itself.",
        bullets: [
            "Moved its transcription and AI summaries from staff laptops to the company's own servers.",
            "Built AI meeting minutes with action items, including for meetings too long for one request.",
            "Packaged it as a Windows app for the staff pilot.",
            "Co-wrote the user guide for staff and the setup notes for IT.",
        ],
        tags: ["Python"],
    },
];